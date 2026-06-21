# Unit tests using the system-installed Google Test
find_package(GTest REQUIRED)
include(GoogleTest)

set(TEST_SOURCES
    test_main.cpp
)

add_executable(bootstrapai_tests ${TEST_SOURCES})
target_link_libraries(bootstrapai_tests PRIVATE
    BootstrapAI_lib
    GTest::gtest
    GTest::gtest_main
)

gtest_discover_tests(bootstrapai_tests)
