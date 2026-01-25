add_library(telemetry
        MetricRegistry.cpp
)

target_include_directories(telemetry PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_include_directories(telemetry PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)