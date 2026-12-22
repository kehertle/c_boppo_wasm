include_guard(GLOBAL)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET wasm32-unknown-unknown)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

function(boppo_add_activity name)
    find_program(WASM_LD wasm-ld HINTS "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../.tools" REQUIRED)
    add_library(${name}_objects OBJECT ${ARGN})
    target_link_libraries(${name}_objects PRIVATE boppo::boppo)
    target_compile_options(${name}_objects PRIVATE -std=c11 -Oz -Wall -Wextra -ffreestanding)

    add_custom_command(OUTPUT ${name}.wasm
        COMMAND "${WASM_LD}" --no-entry --export=_start --export-memory
                -z stack-size=32768 --strip-all -o ${name}.wasm $<TARGET_OBJECTS:${name}_objects>
        DEPENDS ${name}_objects $<TARGET_OBJECTS:${name}_objects>
        COMMAND_EXPAND_LISTS VERBATIM)
    add_custom_target(${name} ALL DEPENDS ${name}.wasm)
endfunction()
