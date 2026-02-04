/**
 * @file riftwine.c
 * @brief RIFT Wine Wrapper - Windows application launcher via Wine
 * 
 * riftwine: Runs Windows applications through Wine with RIFT tomography
 * Supports: .exe, .dll loading with three-pole consensus
 */

#include <rift/rift.h>
#include <rift/trident.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#if defined(RIFT_PLATFORM_WINDOWS)
    #include <windows.h>
    #include <process.h>
#else
    #include <unistd.h>
    #include <sys/wait.h>
    #include <sys/types.h>
#endif

#define RIFTWINE_VERSION "1.0.0-trident"
#define RIFTWINE_MAX_PATH 512
#define RIFTWINE_MAX_ARGS 256

/* ============================================================================
 * Wine Configuration
 * ============================================================================ */
typedef struct {
    char wine_path[RIFTWINE_MAX_PATH];
    char wineprefix[RIFTWINE_MAX_PATH];
    char arch[16];          /* win32 or win64 */
    bool use_trident;       /* Enable three-pole consensus */
    TridentGraph *graph;
} WineConfig;

static WineConfig config = {0};

/* ============================================================================
 * Utility Functions
 * ============================================================================ */
static void print_banner(void) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║     RIFT Wine Wrapper (riftwine) v%s                  ║\n", RIFTWINE_VERSION);
    printf("║     Windows Application Launcher with Trident Consensus      ║\n");
    printf("║     OBINexus Computing - github.com/obinexus                 ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    printf("\n");
}

static void print_help(void) {
    printf("Usage: riftwine [options] <windows-program.exe> [args...]\n");
    printf("\n");
    printf("Options:\n");
    printf("  -p, --prefix <path>   Set WINEPREFIX directory\n");
    printf("  -a, --arch <arch>     Set architecture (win32/win64)\n");
    printf("  -w, --wine <path>     Set Wine executable path\n");
    printf("  -t, --trident         Enable three-pole consensus checking\n");
    printf("  -v, --verbose         Enable verbose output\n");
    printf("  -h, --help            Show this help message\n");
    printf("  --version             Show version information\n");
    printf("\n");
    printf("Environment Variables:\n");
    printf("  WINEPREFIX            Wine prefix directory\n");
    printf("  WINEARCH              Wine architecture (win32/win64)\n");
    printf("  RIFT_WINE             Path to Wine executable\n");
    printf("\n");
    printf("Examples:\n");
    printf("  riftwine notepad.exe\n");
    printf("  riftwine -p ~/.wine_app myapp.exe\n");
    printf("  riftwine -a win64 -t game.exe --fullscreen\n");
    printf("\n");
}

static bool file_exists(const char* path) {
    FILE* f = fopen(path, "r");
    if (f) {
        fclose(f);
        return true;
    }
    return false;
}

static char* find_wine(void) {
    /* Check environment variable first */
    const char* rift_wine = getenv("RIFT_WINE");
    if (rift_wine && file_exists(rift_wine)) {
        return strdup(rift_wine);
    }
    
    /* Try common paths */
    const char* paths[] = {
        "/usr/bin/wine",
        "/usr/local/bin/wine",
        "/opt/wine/bin/wine",
        "/opt/wine-stable/bin/wine",
        "/opt/wine-devel/bin/wine",
        "/opt/wine-staging/bin/wine",
        NULL
    };
    
    for (const char** p = paths; *p; p++) {
        if (file_exists(*p)) {
            return strdup(*p);
        }
    }
    
    /* Try which wine */
    FILE* pipe = popen("which wine 2>/dev/null", "r");
    if (pipe) {
        static char buffer[RIFTWINE_MAX_PATH];
        if (fgets(buffer, sizeof(buffer), pipe)) {
            /* Remove newline */
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len-1] == '\n') {
                buffer[len-1] = '\0';
            }
            pclose(pipe);
            if (strlen(buffer) > 0) {
                return strdup(buffer);
            }
        }
        pclose(pipe);
    }
    
    return NULL;
}

static void init_config(void) {
    /* Find Wine */
    char* wine = find_wine();
    if (wine) {
        strncpy(config.wine_path, wine, sizeof(config.wine_path) - 1);
        free(wine);
    } else {
        strcpy(config.wine_path, "wine");
    }
    
    /* Get WINEPREFIX */
    const char* wineprefix = getenv("WINEPREFIX");
    if (wineprefix) {
        strncpy(config.wineprefix, wineprefix, sizeof(config.wineprefix) - 1);
    } else {
        const char* home = getenv("HOME");
        if (home) {
            snprintf(config.wineprefix, sizeof(config.wineprefix), "%s/.wine", home);
        } else {
            strcpy(config.wineprefix, "~/.wine");
        }
    }
    
    /* Get WINEARCH */
    const char* winearch = getenv("WINEARCH");
    if (winearch) {
        strncpy(config.arch, winearch, sizeof(config.arch) - 1);
    } else {
        strcpy(config.arch, "win64");
    }
    
    config.use_trident = false;
    config.graph = NULL;
}

/* ============================================================================
 * Trident Consensus for Windows Apps
 * ============================================================================ */
static bool check_trident_consensus(const char* program) {
    if (!config.use_trident) {
        return true; /* Skip if disabled */
    }
    
    printf("[riftwine] Checking three-pole consensus...\n");
    
    if (!config.graph) {
        config.graph = trident_graph_create(STRATEGY_HYBRID);
    }
    
    /* Create nodes for the program */
    TridentNode* x_node = trident_graph_add(config.graph, "wine_local", NODE_ROLE_LOCAL, TRIDENT_POLE_X);
    TridentNode* y_node = trident_graph_add(config.graph, "wine_runtime", NODE_ROLE_RUNTIME, TRIDENT_POLE_Y);
    TridentNode* z_node = trident_graph_add(config.graph, "wine_remote", NODE_ROLE_REMOTE, TRIDENT_POLE_Z);
    
    /* Set versions */
    RiftVersion v = rift_semver_parse("1.stable.0.stable.0.stable");
    x_node->version = v;
    y_node->version = v;
    z_node->version = v;
    
    /* Connect nodes */
    trident_node_connect(x_node, y_node, 0);
    trident_node_connect(z_node, y_node, 1);
    
    /* Check consensus */
    ThreePoleConsensus consensus = trident_three_pole_check(config.graph);
    
    printf("[riftwine] X pole (Local):  %s\n", consensus.x_valid ? "✓ VALID" : "✗ INVALID");
    printf("[riftwine] Y pole (Runtime): %s\n", consensus.y_valid ? "✓ VALID" : "✗ INVALID");
    printf("[riftwine] Z pole (Remote):  %s\n", consensus.z_valid ? "✓ VALID" : "✗ INVALID");
    printf("[riftwine] Confidence: %.2f%%\n", consensus.overall_confidence * 100);
    
    return consensus.x_valid && consensus.y_valid && consensus.z_valid;
}

/* ============================================================================
 * Windows PE Analysis (basic)
 * ============================================================================ */
typedef struct {
    uint16_t machine;
    uint16_t num_sections;
    uint32_t timestamp;
    uint32_t entry_point;
    bool is_pe32;
    bool is_pe32plus;
    bool is_dll;
} PEInfo;

static bool analyze_pe(const char* path, PEInfo* info) {
    memset(info, 0, sizeof(PEInfo));
    
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    
    /* Read DOS header */
    uint16_t dos_magic;
    if (fread(&dos_magic, 2, 1, f) != 1 || dos_magic != 0x5A4D) { /* "MZ" */
        fclose(f);
        return false;
    }
    
    /* Seek to PE header offset */
    fseek(f, 0x3C, SEEK_SET);
    uint32_t pe_offset;
    fread(&pe_offset, 4, 1, f);
    
    /* Seek to PE header */
    fseek(f, pe_offset, SEEK_SET);
    
    /* Read PE signature */
    uint32_t pe_sig;
    if (fread(&pe_sig, 4, 1, f) != 1 || pe_sig != 0x00004550) { /* "PE\0\0" */
        fclose(f);
        return false;
    }
    
    /* Read COFF header */
    fread(&info->machine, 2, 1, f);
    fread(&info->num_sections, 2, 1, f);
    fread(&info->timestamp, 4, 1, f);
    fseek(f, 12, SEEK_CUR); /* Skip symbol table info */
    uint16_t opt_header_size;
    fread(&opt_header_size, 2, 1, f);
    uint16_t characteristics;
    fread(&characteristics, 2, 1, f);
    
    info->is_dll = (characteristics & 0x2000) != 0;
    
    /* Read optional header magic */
    if (opt_header_size > 0) {
        uint16_t opt_magic;
        fread(&opt_magic, 2, 1, f);
        info->is_pe32 = (opt_magic == 0x10B);
        info->is_pe32plus = (opt_magic == 0x20B);
        
        /* Read entry point */
        fseek(f, 14, SEEK_CUR);
        fread(&info->entry_point, 4, 1, f);
    }
    
    fclose(f);
    return true;
}

static const char* machine_type_to_string(uint16_t machine) {
    switch (machine) {
        case 0x014C: return "i386 (x86)";
        case 0x8664: return "AMD64 (x64)";
        case 0x01C0: return "ARM";
        case 0xAA64: return "ARM64";
        default: return "Unknown";
    }
}

/* ============================================================================
 * Wine Execution
 * ============================================================================ */
static int execute_wine(const char* program, char** args, int arg_count) {
    /* Check if program exists */
    if (!file_exists(program)) {
        fprintf(stderr, "[riftwine] Error: Program not found: %s\n", program);
        return 1;
    }
    
    /* Analyze PE if it's an executable */
    PEInfo pe_info;
    if (analyze_pe(program, &pe_info)) {
        printf("[riftwine] PE Analysis:\n");
        printf("[riftwine]   Architecture: %s\n", machine_type_to_string(pe_info.machine));
        printf("[riftwine]   Type: %s\n", pe_info.is_dll ? "DLL" : "EXE");
        printf("[riftwine]   Format: %s\n", pe_info.is_pe32plus ? "PE32+" : (pe_info.is_pe32 ? "PE32" : "Unknown"));
        printf("[riftwine]   Sections: %d\n", pe_info.num_sections);
        printf("\n");
    }
    
    /* Check trident consensus */
    if (config.use_trident) {
        if (!check_trident_consensus(program)) {
            fprintf(stderr, "[riftwine] Error: Three-pole consensus failed\n");
            return 1;
        }
        printf("[riftwine] ✓ Consensus achieved, proceeding...\n\n");
    }
    
    /* Build wine command */
    char cmd[RIFTWINE_MAX_PATH * 4] = {0};
    
    /* Set environment */
    char env_prefix[RIFTWINE_MAX_PATH * 2];
    snprintf(env_prefix, sizeof(env_prefix), 
             "WINEPREFIX=\"%s\" WINEARCH=%s ",
             config.wineprefix, config.arch);
    
    strncat(cmd, env_prefix, sizeof(cmd) - strlen(cmd) - 1);
    strncat(cmd, "\"", sizeof(cmd) - strlen(cmd) - 1);
    strncat(cmd, config.wine_path, sizeof(cmd) - strlen(cmd) - 1);
    strncat(cmd, "\" \"", sizeof(cmd) - strlen(cmd) - 1);
    strncat(cmd, program, sizeof(cmd) - strlen(cmd) - 1);
    strncat(cmd, "\"", sizeof(cmd) - strlen(cmd) - 1);
    
    /* Add arguments */
    for (int i = 0; i < arg_count; i++) {
        strncat(cmd, " \"", sizeof(cmd) - strlen(cmd) - 1);
        strncat(cmd, args[i], sizeof(cmd) - strlen(cmd) - 1);
        strncat(cmd, "\"", sizeof(cmd) - strlen(cmd) - 1);
    }
    
    printf("[riftwine] Executing: %s\n", cmd);
    printf("[riftwine] WINEPREFIX: %s\n", config.wineprefix);
    printf("[riftwine] WINEARCH: %s\n", config.arch);
    printf("\n");
    
    /* Execute */
    int result = system(cmd);
    
    printf("\n[riftwine] Program exited with code: %d\n", result);
    
    return result;
}

/* ============================================================================
 * DLL Loading
 * ============================================================================ */
static int load_dll(const char* dll_path) {
    printf("[riftwine] Loading DLL: %s\n", dll_path);
    
    if (!file_exists(dll_path)) {
        fprintf(stderr, "[riftwine] Error: DLL not found: %s\n", dll_path);
        return 1;
    }
    
    /* Analyze DLL */
    PEInfo pe_info;
    if (analyze_pe(dll_path, &pe_info)) {
        printf("[riftwine] DLL Analysis:\n");
        printf("[riftwine]   Architecture: %s\n", machine_type_to_string(pe_info.machine));
        printf("[riftwine]   Sections: %d\n", pe_info.num_sections);
        printf("[riftwine]   Entry Point: 0x%08X\n", pe_info.entry_point);
    }
    
    /* Load via Wine's rundll32 */
    char cmd[RIFTWINE_MAX_PATH * 4] = {0};
    snprintf(cmd, sizeof(cmd),
             "WINEPREFIX=\"%s\" WINEARCH=%s \"%s\" rundll32.exe \"%s\",DllMain",
             config.wineprefix, config.arch, config.wine_path, dll_path);
    
    printf("[riftwine] Executing: %s\n", cmd);
    
    int result = system(cmd);
    return result;
}

/* ============================================================================
 * Main Entry Point
 * ============================================================================ */
int main(int argc, char* argv[]) {
    /* Initialize configuration */
    init_config();
    
    /* Parse arguments */
    int i = 1;
    bool verbose = false;
    char* program = NULL;
    char* program_args[RIFTWINE_MAX_ARGS];
    int program_arg_count = 0;
    
    while (i < argc) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_banner();
            print_help();
            return 0;
        } else if (strcmp(argv[i], "--version") == 0) {
            printf("riftwine version %s\n", RIFTWINE_VERSION);
            return 0;
        } else if (strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--prefix") == 0) {
            if (++i < argc) {
                strncpy(config.wineprefix, argv[i], sizeof(config.wineprefix) - 1);
            }
        } else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--arch") == 0) {
            if (++i < argc) {
                strncpy(config.arch, argv[i], sizeof(config.arch) - 1);
            }
        } else if (strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--wine") == 0) {
            if (++i < argc) {
                strncpy(config.wine_path, argv[i], sizeof(config.wine_path) - 1);
            }
        } else if (strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--trident") == 0) {
            config.use_trident = true;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            verbose = true;
        } else if (argv[i][0] != '-') {
            /* This is the program */
            program = argv[i];
            i++;
            /* Collect remaining args */
            while (i < argc && program_arg_count < RIFTWINE_MAX_ARGS) {
                program_args[program_arg_count++] = argv[i++];
            }
            break;
        } else {
            fprintf(stderr, "[riftwine] Unknown option: %s\n", argv[i]);
            return 1;
        }
        i++;
    }
    
    if (!program) {
        print_banner();
        fprintf(stderr, "[riftwine] Error: No program specified\n");
        fprintf(stderr, "[riftwine] Use -h or --help for usage information\n");
        return 1;
    }
    
    if (verbose) {
        print_banner();
    }
    
    /* Check if it's a DLL */
    size_t len = strlen(program);
    if (len > 4 && strcasecmp(program + len - 4, ".dll") == 0) {
        return load_dll(program);
    }
    
    /* Execute Windows program */
    return execute_wine(program, program_args, program_arg_count);
}
