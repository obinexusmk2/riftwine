/**
 * @file riftsh.c
 * @brief RIFT Shell - Terminal launcher for RIFT applications
 * 
 * riftsh: Loads RIFT modules and executes target applications
 * Cross-platform: Linux, macOS, Windows (MSYS/WSL)
 */

#include <rift/rift.h>
#include <rift/trident.h>
#include <rift/tomography.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#if defined(RIFT_PLATFORM_WINDOWS)
    #include <windows.h>
    #include <direct.h>
    #define getcwd _getcwd
#else
    #include <unistd.h>
    #include <sys/wait.h>
    #include <dlfcn.h>
#endif

#define RIFTSH_VERSION "1.0.0-trident"
#define RIFTSH_MAX_ARGS 256
#define RIFTSH_MAX_PATH 512

/* ============================================================================
 * Shell State
 * ============================================================================ */
typedef struct {
    char cwd[RIFTSH_MAX_PATH];
    char rift_home[RIFTSH_MAX_PATH];
    TridentGraph *graph;
    RiftObi *obi;
    int exit_code;
    bool interactive;
} RiftShell;

static RiftShell shell = {0};

/* ============================================================================
 * Utility Functions
 * ============================================================================ */
static void print_banner(void) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║     RIFT Shell (riftsh) v%s                        ║\n", RIFTSH_VERSION);
    printf("║     Rift is a Flexible Translator - Trident Consensus        ║\n");
    printf("║     OBINexus Computing - github.com/obinexus                 ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    printf("\n");
}

static void print_help(void) {
    printf("Usage: riftsh [options] <command> [args...]\n");
    printf("\n");
    printf("Commands:\n");
    printf("  load <module.so>     Load a RIFT module (.so/.dll/.dylib)\n");
    printf("  run <program>        Execute a program through RIFT\n");
    printf("  resolve              Check three-pole consensus\n");
    printf("  tomo <file>          Perform tomography scan on file\n");
    printf("  version              Show version information\n");
    printf("  help                 Show this help message\n");
    printf("  exit                 Exit the shell\n");
    printf("\n");
    printf("Options:\n");
    printf("  -i, --interactive    Start in interactive mode\n");
    printf("  -v, --verbose        Enable verbose output\n");
    printf("  -h, --help           Show help\n");
    printf("\n");
    printf("Examples:\n");
    printf("  riftsh load ./libmyapp.so\n");
    printf("  riftsh run ./myprogram\n");
    printf("  riftsh -i            # Interactive mode\n");
    printf("\n");
}

static char* trim(char* str) {
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;
    
    char* end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    
    return str;
}

static void parse_args(char* input, char** args, int* argc) {
    *argc = 0;
    char* token = strtok(input, " \t");
    while (token && *argc < RIFTSH_MAX_ARGS) {
        args[(*argc)++] = token;
        token = strtok(NULL, " \t");
    }
    args[*argc] = NULL;
}

/* ============================================================================
 * Command Implementations
 * ============================================================================ */
static int cmd_load(int argc, char** args) {
    if (argc < 2) {
        fprintf(stderr, "riftsh: load: missing module path\n");
        return 1;
    }
    
    const char* path = args[1];
    printf("[riftsh] Loading module: %s\n", path);
    
    RiftModule* module = rift_module_load(path);
    if (!module) {
        fprintf(stderr, "riftsh: load failed: %s\n", rift_module_error());
        return 1;
    }
    
    printf("[riftsh] Module loaded successfully: %s\n", module->path);
    printf("[riftsh] Polarity: %s\n", rift_polarity_tostring(module->polarity));
    
    /* Try to find init symbol */
    void* init_sym = rift_module_symbol(module, "rift_init");
    if (init_sym) {
        printf("[riftsh] Found rift_init symbol\n");
        typedef int (*init_func_t)(void);
        init_func_t init_func = (init_func_t)init_sym;
        int result = init_func();
        printf("[riftsh] rift_init returned: %d\n", result);
    }
    
    /* Note: We keep the module loaded - in a real implementation, 
     * we'd track loaded modules in the shell state */
    
    return 0;
}

static int cmd_run(int argc, char** args) {
    if (argc < 2) {
        fprintf(stderr, "riftsh: run: missing program path\n");
        return 1;
    }
    
    const char* program = args[1];
    printf("[riftsh] Executing: %s\n", program);
    
    /* Build command line with remaining args */
    char cmd[RIFTSH_MAX_PATH * 2] = {0};
    snprintf(cmd, sizeof(cmd), "%s", program);
    
    for (int i = 2; i < argc; i++) {
        strncat(cmd, " ", sizeof(cmd) - strlen(cmd) - 1);
        strncat(cmd, args[i], sizeof(cmd) - strlen(cmd) - 1);
    }
    
    /* Execute through system shell */
    int result = system(cmd);
    
    printf("[riftsh] Program exited with code: %d\n", result);
    return result;
}

static int cmd_resolve(int argc, char** args) {
    (void)argc;
    (void)args;
    
    printf("[riftsh] Checking three-pole consensus...\n");
    
    if (!shell.graph) {
        fprintf(stderr, "riftsh: No graph initialized\n");
        return 1;
    }
    
    ThreePoleConsensus consensus = trident_three_pole_check(shell.graph);
    
    printf("[riftsh] X pole (Local):  %s\n", consensus.x_valid ? "VALID" : "INVALID");
    printf("[riftsh] Y pole (Runtime): %s\n", consensus.y_valid ? "VALID" : "INVALID");
    printf("[riftsh] Z pole (Remote):  %s\n", consensus.z_valid ? "VALID" : "INVALID");
    printf("[riftsh] Overall confidence: %.2f%%\n", consensus.overall_confidence * 100);
    
    if (consensus.x_valid && consensus.y_valid && consensus.z_valid) {
        printf("[riftsh] ✓ Three-pole consensus achieved!\n");
        return 0;
    } else {
        printf("[riftsh] ✗ Consensus failed\n");
        return 1;
    }
}

static int cmd_tomo(int argc, char** args) {
    if (argc < 2) {
        fprintf(stderr, "riftsh: tomo: missing file path\n");
        return 1;
    }
    
    const char* path = args[1];
    printf("[riftsh] Performing tomography scan on: %s\n", path);
    
    /* Open file and get size */
    FILE* f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "riftsh: tomo: cannot open file: %s\n", path);
        return 1;
    }
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    printf("[riftsh] File size: %ld bytes\n", size);
    
    /* Create tomography volume based on file size */
    size_t dim = 1;
    while (dim * dim * dim < (size_t)size && dim < 256) {
        dim *= 2;
    }
    
    TomoVolume* volume = tomo_volume_create(dim, dim, dim, 1.0);
    if (!volume) {
        fprintf(stderr, "riftsh: tomo: failed to create volume\n");
        fclose(f);
        return 1;
    }
    
    /* Read file into volume */
    uint8_t buffer[4096];
    size_t total_read = 0;
    size_t x = 0, y = 0, z = 0;
    
    while (total_read < (size_t)size) {
        size_t to_read = sizeof(buffer);
        if (total_read + to_read > (size_t)size) {
            to_read = (size_t)size - total_read;
        }
        
        size_t n = fread(buffer, 1, to_read, f);
        if (n == 0) break;
        
        /* Place bytes in volume */
        for (size_t i = 0; i < n; i++) {
            TomoVoxel* v = tomo_volume_get(volume, x, y, z);
            if (v) {
                v->density = buffer[i] / 255.0;
                v->occupied = (buffer[i] != 0);
                v->polarity = (buffer[i] & 0x80) ? RIFT_POLARITY_POSITIVE : RIFT_POLARITY_NEGATIVE;
            }
            
            x++;
            if (x >= volume->width) {
                x = 0;
                y++;
                if (y >= volume->height) {
                    y = 0;
                    z++;
                }
            }
        }
        
        total_read += n;
    }
    
    fclose(f);
    
    /* Calculate entropy */
    double entropy = tomo_entropy_shannon(volume);
    printf("[riftsh] Volume dimensions: %zux%zux%zu\n", volume->width, volume->height, volume->depth);
    printf("[riftsh] Occupied voxels: %zu\n", tomo_volume_occupied_count(volume));
    printf("[riftsh] Shannon entropy: %.4f\n", entropy);
    
    tomo_volume_destroy(volume);
    
    return 0;
}

static int cmd_version(int argc, char** args) {
    (void)argc;
    (void)args;
    
    printf("riftsh version %s\n", RIFTSH_VERSION);
    printf("RIFT API version %s\n", RIFT_API_VERSION);
    printf("\n");
    printf("Platform: ");
    
    #if defined(RIFT_PLATFORM_WINDOWS)
        printf("Windows\n");
    #elif defined(RIFT_PLATFORM_MACOS)
        printf("macOS\n");
    #elif defined(RIFT_PLATFORM_LINUX)
        printf("Linux\n");
    #elif defined(RIFT_PLATFORM_UNIX)
        printf("Unix\n");
    #else
        printf("Unknown\n");
    #endif
    
    printf("\n");
    printf("Trident poles: X (Local), Y (Runtime), Z (Remote)\n");
    printf("Consensus threshold: %.0f%%\n", TRIDENT_CONSENSUS_THRESHOLD * 100);
    
    return 0;
}

static int cmd_help(int argc, char** args) {
    (void)argc;
    (void)args;
    print_help();
    return 0;
}

static int cmd_exit(int argc, char** args) {
    (void)argc;
    (void)args;
    printf("[riftsh] Goodbye!\n");
    shell.exit_code = 0;
    return -1; /* Signal to exit */
}

/* ============================================================================
 * Command Dispatch
 * ============================================================================ */
typedef struct {
    const char* name;
    int (*func)(int argc, char** args);
    const char* description;
} Command;

static const Command commands[] = {
    {"load", cmd_load, "Load a RIFT module"},
    {"run", cmd_run, "Execute a program"},
    {"resolve", cmd_resolve, "Check three-pole consensus"},
    {"tomo", cmd_tomo, "Perform tomography scan"},
    {"version", cmd_version, "Show version"},
    {"help", cmd_help, "Show help"},
    {"exit", cmd_exit, "Exit shell"},
    {"quit", cmd_exit, "Exit shell"},
    {NULL, NULL, NULL}
};

static int execute_command(char* input) {
    char* args[RIFTSH_MAX_ARGS];
    int argc = 0;
    
    parse_args(input, args, &argc);
    
    if (argc == 0) return 0;
    
    const char* cmd_name = args[0];
    
    for (const Command* cmd = commands; cmd->name != NULL; cmd++) {
        if (strcmp(cmd_name, cmd->name) == 0) {
            return cmd->func(argc, args);
        }
    }
    
    fprintf(stderr, "riftsh: unknown command: %s\n", cmd_name);
    fprintf(stderr, "riftsh: type 'help' for available commands\n");
    return 1;
}

/* ============================================================================
 * Interactive Mode
 * ============================================================================ */
static void interactive_mode(void) {
    print_banner();
    printf("Type 'help' for available commands, 'exit' to quit.\n\n");
    
    char input[1024];
    
    while (1) {
        printf("riftsh> ");
        fflush(stdout);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        /* Remove trailing newline */
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        char* trimmed = trim(input);
        if (strlen(trimmed) == 0) continue;
        
        int result = execute_command(trimmed);
        if (result == -1) break; /* Exit signal */
        
        shell.exit_code = result;
    }
}

/* ============================================================================
 * Main Entry Point
 * ============================================================================ */
int main(int argc, char* argv[]) {
    /* Initialize shell state */
    getcwd(shell.cwd, sizeof(shell.cwd));
    shell.graph = NULL;
    shell.obi = NULL;
    shell.exit_code = 0;
    shell.interactive = false;
    
    /* Set RIFT_HOME */
    const char* rift_home = getenv("RIFT_HOME");
    if (rift_home) {
        strncpy(shell.rift_home, rift_home, sizeof(shell.rift_home) - 1);
    } else {
        strncpy(shell.rift_home, shell.cwd, sizeof(shell.rift_home) - 1);
    }
    
    /* Parse command line */
    bool interactive = false;
    int cmd_start = 1;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--interactive") == 0) {
            interactive = true;
            cmd_start = i + 1;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            cmd_version(0, NULL);
            return 0;
        }
    }
    
    /* Initialize RIFT graph */
    shell.graph = trident_graph_create(STRATEGY_HYBRID);
    shell.obi = rift_obi_create();
    
    if (interactive || cmd_start >= argc) {
        /* Interactive mode */
        interactive_mode();
    } else {
        /* Execute single command */
        /* Reconstruct command line */
        char cmd_line[4096] = {0};
        for (int i = cmd_start; i < argc; i++) {
            if (i > cmd_start) strncat(cmd_line, " ", sizeof(cmd_line) - strlen(cmd_line) - 1);
            strncat(cmd_line, argv[i], sizeof(cmd_line) - strlen(cmd_line) - 1);
        }
        
        shell.exit_code = execute_command(cmd_line);
    }
    
    /* Cleanup */
    if (shell.graph) {
        trident_graph_destroy(shell.graph);
    }
    if (shell.obi) {
        rift_obi_destroy(shell.obi);
    }
    
    return shell.exit_code;
}
