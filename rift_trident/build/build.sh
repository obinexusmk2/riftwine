#!/bin/bash
# RIFT Trident Build Script
# Cross-platform build for Linux, macOS, Windows (via MinGW)
# Supports: GCC, Clang, MinGW-w64

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Default configuration
CC=${CC:-gcc}
CXX=${CXX:-g++}
BUILD_TYPE=${BUILD_TYPE:-Release}
PLATFORM=${PLATFORM:-$(uname -s)}
ARCH=${ARCH:-$(uname -m)}

# Directories
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$ROOT_DIR/build"
INSTALL_DIR="$ROOT_DIR/install"

# Create directories
mkdir -p "$BUILD_DIR"
mkdir -p "$BUILD_DIR/obj"
mkdir -p "$BUILD_DIR/lib"
mkdir -p "$BUILD_DIR/bin"
mkdir -p "$INSTALL_DIR"

# Compiler flags
CFLAGS_COMMON="-std=c11 -Wall -Wextra -I$ROOT_DIR/include"
CXXFLAGS_COMMON="-std=c++17 -Wall -Wextra -I$ROOT_DIR/include"
LDFLAGS_COMMON="-lm -lpthread"

if [ "$BUILD_TYPE" = "Debug" ]; then
    CFLAGS_COMMON="$CFLAGS_COMMON -g -O0 -DDEBUG"
    CXXFLAGS_COMMON="$CXXFLAGS_COMMON -g -O0 -DDEBUG"
else
    CFLAGS_COMMON="$CFLAGS_COMMON -O3 -DNDEBUG"
    CXXFLAGS_COMMON="$CXXFLAGS_COMMON -O3 -DNDEBUG"
fi

# Platform-specific settings
case "$PLATFORM" in
    Linux*)
        echo -e "${BLUE}Building for Linux ($ARCH)${NC}"
        SHARED_EXT=".so"
        STATIC_EXT=".a"
        EXE_EXT=""
        PLATFORM_FLAGS="-fPIC -fvisibility=hidden"
        LDFLAGS_SHARED="-shared -Wl,-soname,librift.so"
        ;;
    Darwin*)
        echo -e "${BLUE}Building for macOS ($ARCH)${NC}"
        SHARED_EXT=".dylib"
        STATIC_EXT=".a"
        EXE_EXT=""
        PLATFORM_FLAGS="-fPIC -fvisibility=hidden"
        LDFLAGS_SHARED="-dynamiclib -install_name @rpath/librift.dylib"
        ;;
    MINGW*|MSYS*|CYGWIN*)
        echo -e "${BLUE}Building for Windows (MinGW)${NC}"
        SHARED_EXT=".dll"
        STATIC_EXT=".a"
        EXE_EXT=".exe"
        PLATFORM_FLAGS=""
        LDFLAGS_SHARED="-shared -Wl,--out-implib,$BUILD_DIR/lib/librift.a"
        ;;
    *)
        echo -e "${RED}Unknown platform: $PLATFORM${NC}"
        exit 1
        ;;
esac

echo -e "${BLUE}Compiler: $CC${NC}"
echo -e "${BLUE}C++ Compiler: $CXX${NC}"
echo -e "${BLUE}Build type: $BUILD_TYPE${NC}"
echo ""

# Source files
C_SOURCES=(
    "$ROOT_DIR/src/c/rift_core.c"
    "$ROOT_DIR/src/c/trident_core.c"
    "$ROOT_DIR/src/c/tomography.c"
    "$ROOT_DIR/src/c/rift_module.c"
)

CPP_SOURCES=(
    "$ROOT_DIR/src/cpp/rift_cpp_bridge.cpp"
)

SHELL_SOURCES=(
    "$ROOT_DIR/shell/riftsh.c"
    "$ROOT_DIR/shell/riftwine.c"
)

# Function to compile C source
compile_c() {
    local src="$1"
    local obj="$2"
    echo -e "${YELLOW}CC  $src${NC}"
    $CC $CFLAGS_COMMON $PLATFORM_FLAGS -c "$src" -o "$obj"
}

# Function to compile C++ source
compile_cpp() {
    local src="$1"
    local obj="$2"
    echo -e "${YELLOW}CXX $src${NC}"
    $CXX $CXXFLAGS_COMMON $PLATFORM_FLAGS -c "$src" -o "$obj"
}

# Compile C sources
echo -e "${GREEN}=== Compiling C Sources ===${NC}"
C_OBJECTS=()
for src in "${C_SOURCES[@]}"; do
    if [ -f "$src" ]; then
        basename=$(basename "$src" .c)
        obj="$BUILD_DIR/obj/${basename}.o"
        compile_c "$src" "$obj"
        C_OBJECTS+=("$obj")
    else
        echo -e "${RED}Warning: $src not found${NC}"
    fi
done
echo ""

# Compile C++ sources
echo -e "${GREEN}=== Compiling C++ Sources ===${NC}"
CPP_OBJECTS=()
for src in "${CPP_SOURCES[@]}"; do
    if [ -f "$src" ]; then
        basename=$(basename "$src" .cpp)
        obj="$BUILD_DIR/obj/${basename}.o"
        compile_cpp "$src" "$obj"
        CPP_OBJECTS+=("$obj")
    else
        echo -e "${RED}Warning: $src not found${NC}"
    fi
done
echo ""

# Create static library
echo -e "${GREEN}=== Creating Static Library ===${NC}"
STATIC_LIB="$BUILD_DIR/lib/librift${STATIC_EXT}"
echo -e "${YELLOW}AR  $STATIC_LIB${NC}"
ar rcs "$STATIC_LIB" "${C_OBJECTS[@]}" 2>/dev/null || echo -e "${RED}Warning: Could not create static library${NC}"
echo ""

# Create shared library
echo -e "${GREEN}=== Creating Shared Library ===${NC}"
SHARED_LIB="$BUILD_DIR/lib/librift${SHARED_EXT}"
echo -e "${YELLOW}LD  $SHARED_LIB${NC}"
$CC $LDFLAGS_SHARED $PLATFORM_FLAGS -o "$SHARED_LIB" "${C_OBJECTS[@]}" $LDFLAGS_COMMON
echo ""

# Compile shell programs
echo -e "${GREEN}=== Compiling Shell Programs ===${NC}"

# riftsh
if [ -f "$ROOT_DIR/shell/riftsh.c" ]; then
    echo -e "${YELLOW}CC  riftsh.c${NC}"
    $CC $CFLAGS_COMMON $PLATFORM_FLAGS \
        "$ROOT_DIR/shell/riftsh.c" \
        -o "$BUILD_DIR/bin/riftsh${EXE_EXT}" \
        -L"$BUILD_DIR/lib" -lrift $LDFLAGS_COMMON
fi

# riftwine
if [ -f "$ROOT_DIR/shell/riftwine.c" ]; then
    echo -e "${YELLOW}CC  riftwine.c${NC}"
    $CC $CFLAGS_COMMON $PLATFORM_FLAGS \
        "$ROOT_DIR/shell/riftwine.c" \
        -o "$BUILD_DIR/bin/riftwine${EXE_EXT}" \
        -L"$BUILD_DIR/lib" -lrift $LDFLAGS_COMMON
fi
echo ""

# Create test program
echo -e "${GREEN}=== Creating Test Program ===${NC}"
cat > "$BUILD_DIR/test_rift.c" << 'EOF'
#include <rift/rift.h>
#include <rift/trident.h>
#include <stdio.h>

int main(void) {
    printf("=== RIFT Trident Test ===\n\n");
    
    /* Create Obi */
    RiftObi *obi = rift_obi_create();
    printf("Obi (Heart/Soul) created\n");
    printf("Heartbeat: %d%%\n\n", rift_obi_heartbeat(obi));
    
    /* Create graph */
    TridentGraph *graph = trident_graph_create(STRATEGY_HYBRID);
    printf("TridentGraph created (HYBRID strategy)\n\n");
    
    /* Add nodes for each pole */
    TridentNode *x_node = trident_graph_add(graph, "local_repo", NODE_ROLE_LOCAL, TRIDENT_POLE_X);
    TridentNode *y_node = trident_graph_add(graph, "runtime", NODE_ROLE_RUNTIME, TRIDENT_POLE_Y);
    TridentNode *z_node = trident_graph_add(graph, "remote_backup", NODE_ROLE_REMOTE, TRIDENT_POLE_Z);
    
    printf("Nodes created:\n");
    printf("  X (Local):  %s\n", x_node->name);
    printf("  Y (Runtime): %s\n", y_node->name);
    printf("  Z (Remote):  %s\n\n", z_node->name);
    
    /* Set versions */
    RiftVersion v = rift_semver_parse("1.stable.0.stable.0.stable");
    x_node->version = v;
    y_node->version = v;
    z_node->version = v;
    
    /* Connect nodes for consensus */
    trident_node_connect(x_node, y_node, 0);
    trident_node_connect(z_node, y_node, 1);
    
    printf("Connections established:\n");
    printf("  X -> Y (slot 0)\n");
    printf("  Z -> Y (slot 1)\n\n");
    
    /* Check three-pole consensus */
    ThreePoleConsensus consensus = trident_three_pole_check(graph);
    
    printf("Three-Pole Consensus Check:\n");
    printf("  X valid: %s\n", consensus.x_valid ? "YES" : "NO");
    printf("  Y valid: %s\n", consensus.y_valid ? "YES" : "NO");
    printf("  Z valid: %s\n", consensus.z_valid ? "YES" : "NO");
    printf("  Overall confidence: %.2f%%\n\n", consensus.overall_confidence * 100);
    
    if (consensus.x_valid && consensus.y_valid && consensus.z_valid) {
        printf("✓ Three-pole consensus achieved!\n");
    } else {
        printf("✗ Consensus failed\n");
    }
    
    /* Cleanup */
    trident_graph_destroy(graph);
    rift_obi_destroy(obi);
    
    printf("\n=== Test Complete ===\n");
    return 0;
}
EOF

$CC $CFLAGS_COMMON "$BUILD_DIR/test_rift.c" -o "$BUILD_DIR/bin/test_rift${EXE_EXT}" \
    -L"$BUILD_DIR/lib" -lrift $LDFLAGS_COMMON

echo ""

# Summary
echo -e "${GREEN}=== Build Summary ===${NC}"
echo "Static library: $STATIC_LIB"
echo "Shared library: $SHARED_LIB"
echo "Binaries:"
ls -la "$BUILD_DIR/bin/"
echo ""

# Installation
echo -e "${GREEN}=== Installation ===${NC}"
echo "To install system-wide, run:"
echo "  sudo cp $BUILD_DIR/lib/librift${SHARED_EXT} /usr/local/lib/"
echo "  sudo cp -r $ROOT_DIR/include/rift /usr/local/include/"
echo "  sudo ldconfig"
echo ""
echo "Or use local installation:"
echo "  export LD_LIBRARY_PATH=$BUILD_DIR/lib:\$LD_LIBRARY_PATH"
echo "  export C_INCLUDE_PATH=$ROOT_DIR/include:\$C_INCLUDE_PATH"
echo ""

echo -e "${GREEN}Build complete!${NC}"
