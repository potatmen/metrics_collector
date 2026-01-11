enable_testing()

find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

add_executable(telemetry_tests tests.cpp)

target_link_libraries(telemetry_tests PRIVATE
        telemetry
        GTest::gtest
        GTest::gtest_main
        GTest::gmock
)

gtest_discover_tests(telemetry_tests)