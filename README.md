# Boppo C activity

Edit main.c. The starter lights held buttons green and leaves the others dim blue.
The host calls _start and returns to the menu when it exits.

    cmake -S . -B build
    cmake --build build

Output is build/activity.wasm. Put it in its own activity directory under
/sd/activities/user/wasm/ on the tablet. Place any relative audio assets beside it.

Requires CMake 3.20+, Clang with wasm32 support and wasm-ld on PATH or in .tools/.
This checkout uses a local wrapper for Zig 0.13.0's wasm-ld. A fresh checkout
can use LLVM's wasm-ld directly. No libc, Rust or Cargo required.

See boppo.h for the [Boppo host API](https://developer.boppo.com/docs/wasm/).
For button events, held is a ten-bit mask and button is the changed index.
For finished audio events, read audio_id. Pass UTF-8 byte lengths excluding
the terminating zero to command and sound functions.
