add_executable(orderbook_tests
  smoke_test.cpp
)
target_link_libraries(orderbook_tests PRIVATE orderbook orderbook_warnings GTest::gtest_main)

# Registers each TEST() with CTest individually (by running the binary with
# --gtest_list_tests after it is built), so ctest reports per-test results.
include(GoogleTest)
gtest_discover_tests(orderbook_tests)
