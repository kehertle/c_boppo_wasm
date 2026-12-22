cmake_minimum_required(VERSION 3.20)
set(BOPPO_ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." CACHE PATH "Path to c_boppo_wasm")
include("${BOPPO_ROOT}/cmake/Boppo.cmake")
project(button_lights LANGUAGES C)

if(NOT TARGET boppo::boppo)
    add_subdirectory("${BOPPO_ROOT}" boppo)
endif()

boppo_add_activity(${PROJECT_NAME} main.c)
