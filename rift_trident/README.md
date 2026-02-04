# RIFT Trident - Three-Pole Consensus Symbolic Interpreter

**RIFT**: Rift is a Flexible Translator  
**Trident**: Three-pole consensus system for dependency resolution (X, Y, Z)

[![License: OBINexus NT](https://img.shields.io/badge/License-OBINexus%20NT-blue.svg)](LICENSE)
[![Platform: Linux|macOS|Windows](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20Windows-green.svg)]()

---

## Overview

RIFT Trident is a **tomography-based dependency resolution system** that uses a three-pole consensus model to validate and execute applications across platforms. It provides:

- **Three-Pole Consensus**: X (Local/Upload), Y (Runtime), Z (Remote/Backup)
- **Symbolic Interpretation**: Parse and resolve symbolic expressions
- **Tomography**: Spatial dependency resolution using 3D coordinates
- **Cross-Platform**: Linux, macOS, Windows (via MSYS/WSL/Wine)
- **Multi-Language**: C, C++, C# bindings

---

## Architecture

### The Trident Model

```
        X (Upload/Local)
           \
            \
             Y (Runtime)  ← Consensus Point
            /
           /
        Z (Backup/Remote)
```

**Consensus Rule**: A node binds IFF both incoming versions are identical (2-of-2 consensus)

### Core Components

| Component | Description | Igbo Name |
|-----------|-------------|-----------|
| **Obi** | Heart/Soul - Central coordinator | Obi (Heart) |
| **Eze** | Power/Leader - Trident node | Eze (King) |
| **Uche** | Knowledge/Wisdom - Resolver pointer | Uche (Mind) |
| **Iota** | Shared power - Row/Column matrix | Iota |

---

## Directory Structure

```
rift_trident/
├── include/rift/          # Header files
│   ├── rift.h             # Core API
│   ├── trident.h          # Three-pole consensus
│   └── tomography.h       # Spatial resolution
├── src/
│   ├── c/                 # C implementation
│   │   ├── rift_core.c    # Obi, Eze, Uche
│   │   ├── trident_core.c # Trident graph
│   │   ├── tomography.c   # 3D coordinates
│   │   └── rift_module.c  # Dynamic loading
│   ├── cpp/               # C++ bridge
│   │   └── rift_cpp_bridge.cpp
│   └── csharp/            # C# bindings
│       └── RiftTrident.cs
├── shell/                 # Shell programs
│   ├── riftsh.c           # RIFT shell launcher
│   └── riftwine.c         # Wine wrapper
├── tests/                 # Test suite
│   └── test_rift.c
├── build/                 # Build scripts
│   ├── build.sh           # Unix build
│   └── build.bat          # Windows build
└── CMakeLists.txt         # CMake configuration
```

---

## Building

### Prerequisites

- C11 compiler (GCC, Clang, MSVC)
- C++17 compiler (for C++ bridge)
- CMake 3.10+ (optional)
- Wine (for riftwine on Unix)

### Unix/Linux/macOS

```bash
# Using the build script
cd rift_trident
chmod +x build/build.sh
./build/build.sh

# Or using CMake
mkdir build && cd build
cmake ..
make
sudo make install
```

### Windows (MinGW)

```cmd
:: Using the batch file
cd rift_trident
build\build.bat

:: Or using CMake
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
```

### Windows (MSVC)

```cmd
mkdir build && cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
```

---

## Usage

### 1. RIFT Shell (riftsh)

Interactive shell for loading and executing RIFT modules:

```bash
# Interactive mode
riftsh

# Load a module
riftsh load ./libmyapp.so

# Run a program
riftsh run ./myprogram

# Check three-pole consensus
riftsh resolve

# Perform tomography scan
riftsh tomo ./myfile.bin
```

### 2. RIFT Wine (riftwine)

Run Windows applications through Wine with Trident consensus:

```bash
# Run a Windows executable
riftwine notepad.exe

# With specific Wine prefix
riftwine -p ~/.wine_app myapp.exe

# Enable three-pole consensus
riftwine -t game.exe --fullscreen

# Load a DLL
riftwine mylibrary.dll
```

### 3. C API

```c
#include <rift/rift.h>
#include <rift/trident.h>

int main(void) {
    // Create Obi (Heart/Soul)
    RiftObi *obi = rift_obi_create();
    
    // Create Trident graph
    TridentGraph *graph = trident_graph_create(STRATEGY_HYBRID);
    
    // Add nodes for each pole
    TridentNode *x = trident_graph_add(graph, "local", NODE_ROLE_LOCAL, TRIDENT_POLE_X);
    TridentNode *y = trident_graph_add(graph, "runtime", NODE_ROLE_RUNTIME, TRIDENT_POLE_Y);
    TridentNode *z = trident_graph_add(graph, "remote", NODE_ROLE_REMOTE, TRIDENT_POLE_Z);
    
    // Set versions
    RiftVersion v = rift_semver_parse("1.stable.0.stable.0.stable");
    x->version = v;
    y->version = v;
    z->version = v;
    
    // Connect for consensus
    trident_node_connect(x, y, 0);
    trident_node_connect(z, y, 1);
    
    // Check three-pole consensus
    ThreePoleConsensus consensus = trident_three_pole_check(graph);
    if (consensus.x_valid && consensus.y_valid && consensus.z_valid) {
        printf("Three-pole consensus achieved!\n");
    }
    
    // Cleanup
    trident_graph_destroy(graph);
    rift_obi_destroy(obi);
    
    return 0;
}
```

### 4. C++ API

```cpp
#include <rift/rift.h>
#include <rift/trident.h>
#include <memory>

using namespace rift;

int main() {
    // Create graph
    auto graph = std::make_shared<Graph>(STRATEGY_HYBRID);
    
    // Add nodes
    auto x = graph->addNode("local", NODE_ROLE_LOCAL, TRIDENT_POLE_X);
    auto y = graph->addNode("runtime", NODE_ROLE_RUNTIME, TRIDENT_POLE_Y);
    auto z = graph->addNode("remote", NODE_ROLE_REMOTE, TRIDENT_POLE_Z);
    
    // Set versions
    x->setVersion(Version::parse("1.stable.0.stable.0.stable"));
    y->setVersion(Version::parse("1.stable.0.stable.0.stable"));
    z->setVersion(Version::parse("1.stable.0.stable.0.stable"));
    
    // Connect nodes
    x->connectTo(y, 0);
    z->connectTo(y, 1);
    
    // Check consensus
    if (graph->checkThreePoleConsensus()) {
        std::cout << "Consensus achieved!" << std::endl;
    }
    
    return 0;
}
```

### 5. C# API

```csharp
using RiftTrident;

class Program {
    static void Main(string[] args) {
        using (var graph = new Graph(ResolutionStrategy.Hybrid)) {
            var x = graph.AddNode("local", TridentNodeRole.Local, TridentPole.X);
            var y = graph.AddNode("runtime", TridentNodeRole.Runtime, TridentPole.Y);
            var z = graph.AddNode("remote", TridentNodeRole.Remote, TridentPole.Z);
            
            x.SetVersion(Version.Parse("1.stable.0.stable.0.stable"));
            y.SetVersion(Version.Parse("1.stable.0.stable.0.stable"));
            z.SetVersion(Version.Parse("1.stable.0.stable.0.stable"));
            
            x.ConnectTo(y, 0);
            z.ConnectTo(y, 1);
            
            if (graph.CheckThreePoleConsensus()) {
                Console.WriteLine("Consensus achieved!");
            }
        }
    }
}
```

---

## SemVerX Versioning

RIFT uses an extended semantic versioning system:

```
major.{legacy|experimental|beta|stable|lts}.
minor.{legacy|experimental|beta|stable|lts}.
patch.{legacy|experimental|beta|stable|lts}
```

Example: `4.stable.17.beta.2.stable`

---

## Tomography

Spatial dependency resolution using 3D coordinates:

```c
// Create volume
TomoVolume *volume = tomo_volume_create(64, 64, 64, 1.0);

// Set voxel
TomoVoxel voxel = {
    .x = 10.0, .y = 10.0, .z = 10.0,
    .density = 0.5,
    .occupied = true,
    .polarity = RIFT_POLARITY_POSITIVE
};
tomo_volume_set(volume, 10, 10, 10, voxel);

// Ray casting
TomoRay ray = {
    .origin = {0.0, 0.0, 0.0},
    .direction = {1.0, 1.0, 1.0},
    .length = 100.0,
    .intensity = 1.0
};
TomoScanResult result = tomo_ray_cast(volume, ray);

// Calculate entropy
double entropy = tomo_entropy_shannon(volume);
```

---

## Dynamic Module Loading

Load `.so`, `.dll`, or `.dylib` files at runtime:

```c
// Load module
RiftModule *mod = rift_module_load("./libmyplugin.so");
if (!mod) {
    fprintf(stderr, "Error: %s\n", rift_module_error());
    return 1;
}

// Get symbol
void *sym = rift_module_symbol(mod, "my_function");
typedef int (*my_func_t)(void);
my_func_t my_func = (my_func_t)sym;
int result = my_func();

// Unload
rift_module_unload(mod);
```

---

## Testing

```bash
# Run test suite
./build/bin/test_rift

# Expected output:
# === Test: Obi Operations ===
# PASS: Obi created successfully
# PASS: Heartbeat in valid range
# ...
# === ALL TESTS PASSED ===
```

---

## Platform Support

| Platform | Status | Notes |
|----------|--------|-------|
| Linux    | ✅ Full | Native support |
| macOS    | ✅ Full | Native support |
| Windows  | ✅ Full | MinGW/MSVC |
| WSL      | ✅ Full | Linux subsystem |
| MSYS2    | ✅ Full | Windows shell |

---

## License

OBINexus NT License v1.0 - See [LICENSE](LICENSE) file

---

## Author

**Nnamdi Michael Okpala** (OBINexus Computing)  
GitHub: [@obinexus](https://github.com/obinexus)

---

## Acknowledgments

- Igbo philosophy: Obi (Heart), Uche (Mind), Eze (Power)
- SemVerX: Extended semantic versioning
- Tomography: Spatial dependency resolution inspired by medical imaging

---

*"For what is yet to be, I became."* — Nnamdi Okpala, OBINexus Computing
