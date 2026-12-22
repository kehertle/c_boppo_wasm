# Boppo C bindings

[include/boppo.h](include/boppo.h) is a header-only C11 library for the
[Boppo Wasm API](https://developer.boppo.com/docs/wasm/). It exposes the host
functions and decodes events with `boppo_wait()`. The CMake target is
`boppo::boppo`. Each activity owns its `_start` function and event loop.

Requires CMake 3.20+, Clang with wasm32 support and wasm-ld. This checkout
uses a local Zig wrapper for wasm-ld in .tools/. A fresh checkout can use
LLVM's wasm-ld on PATH. No Rust, Cargo or libc required.

## Build from the repository root

    cmake -S . -B build
    cmake --build build

The [button lights example](examples/button_lights/) turns held buttons green.
Output is `build/examples/button_lights/button_lights.wasm`. Both root and
standalone builds generate `compile_commands.json` in their build directory.

## Start a new activity

Copy only the example sources and CMake file. From the repository root run

    mkdir ../my_activity
    cp examples/button_lights/{CMakeLists.txt,main.c} ../my_activity/
    cmake -S ../my_activity -B ../my_activity/build -DBOPPO_ROOT="$PWD"
    cmake --build ../my_activity/build

Change `project(button_lights LANGUAGES C)` to use your activity name.
List any extra C sources after main.c in `boppo_add_activity`.
Keep audio assets beside the resulting Wasm file on the device.
