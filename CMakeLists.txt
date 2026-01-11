cmake_minimum_required(VERSION 3.31)
project(telemetry LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(telemetry
        src/MetricRegistry.cpp
)

target_include_directories(telemetry PUBLIC  ${PROJECT_SOURCE_DIR}/include)

target_include_directories(telemetry PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(tests)