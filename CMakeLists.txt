cmake_minimum_required(VERSION 3.20)
include(cmake/Boppo.cmake)
project(c_boppo_wasm LANGUAGES C)

add_library(boppo INTERFACE)
add_library(boppo::boppo ALIAS boppo)
target_include_directories(boppo INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(boppo INTERFACE c_std_11)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    add_subdirectory(activities/button_lights)
endif()
