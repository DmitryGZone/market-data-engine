include(Catch)

add_executable(mde_tests
    test_logger.cpp
    test_string_utils.cpp
)
target_link_libraries(mde_tests PRIVATE mde_core Catch2::Catch2WithMain)
mde_set_warnings(mde_tests)

catch_discover_tests(mde_tests)
