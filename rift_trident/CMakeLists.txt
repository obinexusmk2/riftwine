# RIFT Trident - CMake Build Configuration
# Cross-platform build for Linux, macOS, Windows

cmake_minimum_required(VERSION 3.10)
project(RIFTTrident VERSION 1.0.0 LANGUAGES C CXX)

# C/C++ Standards
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(BUILD_TESTS "Build test programs" ON)
option(BUILD_SHELL "Build shell programs (riftsh, riftwine)" ON)
option(BUILD_CSHARP "Build C# bindings" OFF)

# Platform detection
if(WIN32)
    set(RIFT_PLATFORM "windows")
    add_definitions(-DRIFT_PLATFORM_WINDOWS)
elseif(APPLE)
    set(RIFT_PLATFORM "macos")
    add_definitions(-DRIFT_PLATFORM_MACOS)
elseif(UNIX)
    set(RIFT_PLATFORM "linux")
    add_definitions(-DRIFT_PLATFORM_LINUX)
endif()

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /WX-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(-g -O0)
    else()
        add_compile_options(-O3)
    endif()
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(RIFT_C_SOURCES
    src/c/rift_core.c
    src/c/trident_core.c
    src/c/tomography.c
    src/c/rift_module.c
)

set(RIFT_CPP_SOURCES
    src/cpp/rift_cpp_bridge.cpp
)

set(RIFT_HEADERS
    include/rift/rift.h
    include/rift/trident.h
    include/rift/tomography.h
)

# Create static library
add_library(rift_static STATIC ${RIFT_C_SOURCES})
set_target_properties(rift_static PROPERTIES
    OUTPUT_NAME "rift"
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# Create shared library
add_library(rift_shared SHARED ${RIFT_C_SOURCES})
set_target_properties(rift_shared PROPERTIES
    OUTPUT_NAME "rift"
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    C_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)

target_link_libraries(rift_shared PUBLIC m pthread)

# C++ bridge library
add_library(rift_cpp STATIC ${RIFT_CPP_SOURCES})
set_target_properties(rift_cpp PROPERTIES
    OUTPUT_NAME "riftcpp"
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)
target_link_libraries(rift_cpp PUBLIC rift_shared)

# Shell programs
if(BUILD_SHELL)
    # riftsh
    add_executable(riftsh shell/riftsh.c)
    set_target_properties(riftsh PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
    target_link_libraries(riftsh PRIVATE rift_shared)
    
    # riftwine
    add_executable(riftwine shell/riftwine.c)
    set_target_properties(riftwine PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
    target_link_libraries(riftwine PRIVATE rift_shared)
endif()

# Test program
if(BUILD_TESTS)
    add_executable(test_rift tests/test_rift.c)
    set_target_properties(test_rift PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
    target_link_libraries(test_rift PRIVATE rift_shared)
endif()

# C# bindings
if(BUILD_CSHARP)
    find_package(CSharp REQUIRED)
    if(CSHARP_FOUND)
        csharp_add_library(RiftTrident src/csharp/RiftTrident.cs)
    endif()
endif()

# Installation
install(TARGETS rift_static rift_shared rift_cpp
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${RIFT_HEADERS}
    DESTINATION include/rift
)

if(BUILD_SHELL)
    install(TARGETS riftsh riftwine
        RUNTIME DESTINATION bin
    )
endif()

# Package configuration
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_BINARY_DIR}/RIFTTridentConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# Print configuration
message(STATUS "")
message(STATUS "RIFT Trident Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Platform: ${RIFT_PLATFORM}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Shared libs: ${BUILD_SHARED_LIBS}")
message(STATUS "  Build tests: ${BUILD_TESTS}")
message(STATUS "  Build shell: ${BUILD_SHELL}")
message(STATUS "  Build C#: ${BUILD_CSHARP}")
message(STATUS "")
