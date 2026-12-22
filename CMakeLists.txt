cmake_minimum_required(VERSION 3.20)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET wasm32-unknown-unknown)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
project(c_boppo_wasm LANGUAGES C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_program(WASM_LD wasm-ld HINTS "${CMAKE_SOURCE_DIR}/.tools" REQUIRED)
add_library(activity OBJECT main.c)
target_compile_options(activity PRIVATE -std=c11 -Oz -Wall -Wextra -ffreestanding)

add_custom_command(OUTPUT activity.wasm
    COMMAND "${WASM_LD}" --no-entry --export=_start --export-memory
            -z stack-size=32768 --strip-all -o activity.wasm $<TARGET_OBJECTS:activity>
    DEPENDS activity $<TARGET_OBJECTS:activity>
    VERBATIM)
add_custom_target(wasm ALL DEPENDS activity.wasm)
