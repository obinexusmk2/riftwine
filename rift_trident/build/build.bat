@echo off
REM RIFT Trident Build Script for Windows
REM Supports: MSVC, MinGW-w64

setlocal EnableDelayedExpansion

REM Colors (not supported in standard cmd, but we'll use echo)
set "BUILD_TYPE=Release"
set "GENERATOR=MinGW Makefiles"
set "CC=gcc"
set "CXX=g++"

REM Check for CMake
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo Error: CMake not found in PATH
    echo Please install CMake from https://cmake.org/
    exit /b 1
)

REM Check for compiler
where %CC% >nul 2>nul
if %errorlevel% neq 0 (
    echo Error: Compiler %CC% not found in PATH
    echo Please install MinGW-w64 or MSVC
    exit /b 1
)

REM Get script directory
set "SCRIPT_DIR=%~dp0"
set "ROOT_DIR=%SCRIPT_DIR%.."
set "BUILD_DIR=%ROOT_DIR%\build\windows"
set "INSTALL_DIR=%ROOT_DIR%\install"

REM Create directories
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
if not exist "%BUILD_DIR%\obj" mkdir "%BUILD_DIR%\obj"
if not exist "%BUILD_DIR%\lib" mkdir "%BUILD_DIR%\lib"
if not exist "%BUILD_DIR%\bin" mkdir "%BUILD_DIR%\bin"
if not exist "%INSTALL_DIR%" mkdir "%INSTALL_DIR%"

echo ========================================
echo RIFT Trident Windows Build
echo ========================================
echo Compiler: %CC%
echo Build type: %BUILD_TYPE%
echo.

REM Set compiler flags
set "CFLAGS=-std=c11 -Wall -Wextra -I%ROOT_DIR%\include"
set "CXXFLAGS=-std=c++17 -Wall -Wextra -I%ROOT_DIR%\include"

if "%BUILD_TYPE%"=="Debug" (
    set "CFLAGS=%CFLAGS% -g -O0 -DDEBUG"
    set "CXXFLAGS=%CXXFLAGS% -g -O0 -DDEBUG"
) else (
    set "CFLAGS=%CFLAGS% -O3 -DNDEBUG"
    set "CXXFLAGS=%CXXFLAGS% -O3 -DNDEBUG"
)

REM Source files
set "C_SOURCES=%ROOT_DIR%\src\c\rift_core.c %ROOT_DIR%\src\c\trident_core.c %ROOT_DIR%\src\c\tomography.c %ROOT_DIR%\src\c\rift_module.c"
set "CPP_SOURCES=%ROOT_DIR%\src\cpp\rift_cpp_bridge.cpp"

REM Compile C sources
echo === Compiling C Sources ===
for %%f in (%C_SOURCES%) do (
    echo CC  %%~nxf
    %CC% %CFLAGS% -c "%%f" -o "%BUILD_DIR%\obj\%%~nf.o"
    if !errorlevel! neq 0 (
        echo Error compiling %%~nxf
        exit /b 1
    )
)
echo.

REM Create static library
echo === Creating Static Library ===
echo AR  librift.a
ar rcs "%BUILD_DIR%\lib\librift.a" "%BUILD_DIR%\obj\*.o"
if %errorlevel% neq 0 (
    echo Warning: Could not create static library
)
echo.

REM Create DLL
echo === Creating DLL ===
echo LD  rift.dll
%CC% -shared -Wl,--out-implib,"%BUILD_DIR%\lib\librift.a" -o "%BUILD_DIR%\lib\rift.dll" "%BUILD_DIR%\obj\*.o" -lm
if %errorlevel% neq 0 (
    echo Error creating DLL
    exit /b 1
)
echo.

REM Compile C++ bridge
echo === Compiling C++ Bridge ===
echo CXX rift_cpp_bridge.cpp
%CXX% %CXXFLAGS% -c "%ROOT_DIR%\src\cpp\rift_cpp_bridge.cpp" -o "%BUILD_DIR%\obj\rift_cpp_bridge.o"
if %errorlevel% neq 0 (
    echo Error compiling C++ bridge
    exit /b 1
)

ar rcs "%BUILD_DIR%\lib\libriftcpp.a" "%BUILD_DIR%\obj\rift_cpp_bridge.o"
echo.

REM Compile shell programs
echo === Compiling Shell Programs ===

REM riftsh
echo CC  riftsh.c
%CC% %CFLAGS% "%ROOT_DIR%\shell\riftsh.c" -o "%BUILD_DIR%\bin\riftsh.exe" -L"%BUILD_DIR%\lib" -lrift -lm
if %errorlevel% neq 0 (
    echo Error compiling riftsh
    exit /b 1
)

REM riftwine
echo CC  riftwine.c
%CC% %CFLAGS% "%ROOT_DIR%\shell\riftwine.c" -o "%BUILD_DIR%\bin\riftwine.exe" -L"%BUILD_DIR%\lib" -lrift -lm
if %errorlevel% neq 0 (
    echo Error compiling riftwine
    exit /b 1
)
echo.

REM Create test program
echo === Creating Test Program ===
> "%BUILD_DIR%\test_rift.c" (
    echo #include ^<rift/rift.h^>
    echo #include ^<rift/trident.h^>
    echo #include ^<stdio.h^>
    echo.
    echo int main^(void^) {
    echo     printf^("=== RIFT Trident Test ===\n\n"^);
    echo.
    echo     RiftObi *obi = rift_obi_create^(^);
    echo     printf^("Obi ^(Heart/Soul^) created\n"^);
    echo     printf^("Heartbeat: %%d%%\%\n\n", rift_obi_heartbeat^(obi^)^);
    echo.
    echo     TridentGraph *graph = trident_graph_create^(STRATEGY_HYBRID^);
    echo     printf^("TridentGraph created ^(HYBRID strategy^)\n\n"^);
    echo.
    echo     TridentNode *x_node = trident_graph_add^(graph, "local_repo", NODE_ROLE_LOCAL, TRIDENT_POLE_X^);
    echo     TridentNode *y_node = trident_graph_add^(graph, "runtime", NODE_ROLE_RUNTIME, TRIDENT_POLE_Y^);
    echo     TridentNode *z_node = trident_graph_add^(graph, "remote_backup", NODE_ROLE_REMOTE, TRIDENT_POLE_Z^);
    echo.
    echo     printf^("Nodes created:\n"^);
    echo     printf^("  X ^(Local^):  %%s\n", x_node-^>name^);
    echo     printf^("  Y ^(Runtime^): %%s\n", y_node-^>name^);
    echo     printf^("  Z ^(Remote^):  %%s\n\n", z_node-^>name^);
    echo.
    echo     RiftVersion v = rift_semver_parse^("1.stable.0.stable.0.stable"^);
    echo     x_node-^>version = v;
    echo     y_node-^>version = v;
    echo     z_node-^>version = v;
    echo.
    echo     trident_node_connect^(x_node, y_node, 0^);
    echo     trident_node_connect^(z_node, y_node, 1^);
    echo.
    echo     printf^("Connections established:\n"^);
    echo     printf^("  X -^> Y ^(slot 0^)\n"^);
    echo     printf^("  Z -^> Y ^(slot 1^)\n\n"^);
    echo.
    echo     ThreePoleConsensus consensus = trident_three_pole_check^(graph^);
    echo.
    echo     printf^("Three-Pole Consensus Check:\n"^);
    echo     printf^("  X valid: %%s\n", consensus.x_valid ? "YES" : "NO"^);
    echo     printf^("  Y valid: %%s\n", consensus.y_valid ? "YES" : "NO"^);
    echo     printf^("  Z valid: %%s\n", consensus.z_valid ? "YES" : "NO"^);
    echo     printf^("  Overall confidence: %%.2f%%\%\n\n", consensus.overall_confidence * 100^);
    echo.
    echo     if ^(consensus.x_valid ^&^& consensus.y_valid ^&^& consensus.z_valid^) {
    echo         printf^("Three-pole consensus achieved!\n"^);
    echo     } else {
    echo         printf^("Consensus failed\n"^);
    echo     }
    echo.
    echo     trident_graph_destroy^(graph^);
    echo     rift_obi_destroy^(obi^);
    echo.
    echo     printf^("\n=== Test Complete ===\n"^);
    echo     return 0;
    echo }
)

%CC% %CFLAGS% "%BUILD_DIR%\test_rift.c" -o "%BUILD_DIR%\bin\test_rift.exe" -L"%BUILD_DIR%\lib" -lrift -lm
if %errorlevel% neq 0 (
    echo Error compiling test program
    exit /b 1
)
echo.

REM Summary
echo === Build Summary ===
echo Static library: %BUILD_DIR%\lib\librift.a
echo DLL: %BUILD_DIR%\lib\rift.dll
echo Binaries:
dir /b "%BUILD_DIR%\bin\*.exe" 2>nul
echo.

echo === Installation ===
echo To use RIFT, add to your PATH:
echo   set PATH=%BUILD_DIR%\bin;%%PATH%%
echo   set LIBRARY_PATH=%BUILD_DIR%\lib
echo.

echo Build complete!
pause
