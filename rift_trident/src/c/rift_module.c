/**
 * @file rift_module.c
 * @brief RIFT Dynamic Module Loading (.so/.dll)
 * Cross-platform support for Linux, macOS, Windows
 */

#include <rift/rift.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* Platform-specific includes */
#if defined(RIFT_PLATFORM_WINDOWS)
    #include <windows.h>
#elif defined(RIFT_PLATFORM_LINUX) || defined(RIFT_PLATFORM_MACOS) || defined(RIFT_PLATFORM_UNIX)
    #include <dlfcn.h>
#endif

/* Thread-local error buffer */
static __thread char module_error_buffer[512] = {0};

/* ============================================================================
 * Error Handling
 * ============================================================================ */
static void set_module_error(const char *msg) {
    strncpy(module_error_buffer, msg, sizeof(module_error_buffer) - 1);
}

const char* rift_module_error(void) {
    return module_error_buffer;
}

/* ============================================================================
 * Module Loading
 * ============================================================================ */
RiftModule* rift_module_load(const char *path) {
    if (!path) {
        set_module_error("Null path provided");
        return NULL;
    }
    
    RiftModule *module = (RiftModule*)calloc(1, sizeof(RiftModule));
    if (!module) {
        set_module_error("Failed to allocate RiftModule");
        return NULL;
    }
    
    strncpy(module->path, path, sizeof(module->path) - 1);
    module->is_loaded = false;
    module->polarity = RIFT_POLARITY_EPSILON;
    
#if defined(RIFT_PLATFORM_WINDOWS)
    /* Windows: Use LoadLibraryA */
    HMODULE handle = LoadLibraryA(path);
    if (!handle) {
        DWORD error = GetLastError();
        snprintf(module_error_buffer, sizeof(module_error_buffer),
                 "Failed to load module '%s': Windows error %lu", path, error);
        free(module);
        return NULL;
    }
    module->handle = (void*)handle;
    module->is_loaded = true;
    
#elif defined(RIFT_PLATFORM_LINUX) || defined(RIFT_PLATFORM_MACOS) || defined(RIFT_PLATFORM_UNIX)
    /* Unix: Use dlopen */
    void *handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        const char *dl_error = dlerror();
        snprintf(module_error_buffer, sizeof(module_error_buffer),
                 "Failed to load module '%s': %s", path, dl_error ? dl_error : "unknown error");
        free(module);
        return NULL;
    }
    module->handle = handle;
    module->is_loaded = true;
#else
    set_module_error("Dynamic loading not supported on this platform");
    free(module);
    return NULL;
#endif
    
    module->polarity = RIFT_POLARITY_POSITIVE;
    return module;
}

/* ============================================================================
 * Symbol Resolution
 * ============================================================================ */
void* rift_module_symbol(RiftModule *module, const char *symbol_name) {
    if (!module || !module->is_loaded || !symbol_name) {
        set_module_error("Invalid parameters");
        return NULL;
    }
    
#if defined(RIFT_PLATFORM_WINDOWS)
    /* Windows: Use GetProcAddress */
    HMODULE handle = (HMODULE)module->handle;
    FARPROC symbol = GetProcAddress(handle, symbol_name);
    if (!symbol) {
        DWORD error = GetLastError();
        snprintf(module_error_buffer, sizeof(module_error_buffer),
                 "Failed to find symbol '%s': Windows error %lu", symbol_name, error);
        return NULL;
    }
    return (void*)symbol;
    
#elif defined(RIFT_PLATFORM_LINUX) || defined(RIFT_PLATFORM_MACOS) || defined(RIFT_PLATFORM_UNIX)
    /* Unix: Use dlsym */
    void *symbol = dlsym(module->handle, symbol_name);
    if (!symbol) {
        const char *dl_error = dlerror();
        snprintf(module_error_buffer, sizeof(module_error_buffer),
                 "Failed to find symbol '%s': %s", symbol_name, dl_error ? dl_error : "unknown error");
        return NULL;
    }
    return symbol;
#else
    set_module_error("Symbol resolution not supported on this platform");
    return NULL;
#endif
}

/* ============================================================================
 * Module Unloading
 * ============================================================================ */
bool rift_module_unload(RiftModule *module) {
    if (!module) {
        set_module_error("Null module");
        return false;
    }
    
    if (!module->is_loaded) {
        /* Already unloaded */
        free(module);
        return true;
    }
    
#if defined(RIFT_PLATFORM_WINDOWS)
    HMODULE handle = (HMODULE)module->handle;
    if (!FreeLibrary(handle)) {
        DWORD error = GetLastError();
        snprintf(module_error_buffer, sizeof(module_error_buffer),
                 "Failed to unload module: Windows error %lu", error);
        return false;
    }
    
#elif defined(RIFT_PLATFORM_LINUX) || defined(RIFT_PLATFORM_MACOS) || defined(RIFT_PLATFORM_UNIX)
    if (dlclose(module->handle) != 0) {
        const char *dl_error = dlerror();
        snprintf(module_error_buffer, sizeof(module_error_buffer),
                 "Failed to unload module: %s", dl_error ? dl_error : "unknown error");
        return false;
    }
#else
    set_module_error("Module unloading not supported on this platform");
    return false;
#endif
    
    module->is_loaded = false;
    free(module);
    return true;
}

/* ============================================================================
 * Platform-specific Helpers
 * ============================================================================ */

/* Get the appropriate library extension for the platform */
const char* rift_module_extension(void) {
#if defined(RIFT_PLATFORM_WINDOWS)
    return ".dll";
#elif defined(RIFT_PLATFORM_MACOS)
    return ".dylib";
#else
    return ".so";
#endif
}

/* Get the appropriate library prefix for the platform */
const char* rift_module_prefix(void) {
#if defined(RIFT_PLATFORM_WINDOWS)
    return "";
#else
    return "lib";
#endif
}

/* Build a platform-specific library path */
char* rift_module_build_path(const char *name, char *buffer, size_t buflen) {
    if (!name || !buffer || buflen == 0) return NULL;
    
    snprintf(buffer, buflen, "%s%s%s",
             rift_module_prefix(), name, rift_module_extension());
    
    return buffer;
}
