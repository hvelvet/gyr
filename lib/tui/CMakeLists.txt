cmake_minimum_required(VERSION 3.20)

project(gyr_tui
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(gyr_tui STATIC
    src/buf.cpp
)

target_include_directories(gyr_tui
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/std
)

target_compile_features(gyr_tui
    PUBLIC
        cxx_std_17
)

set_target_properties(gyr_tui PROPERTIES
    CXX_EXTENSIONS OFF
)
