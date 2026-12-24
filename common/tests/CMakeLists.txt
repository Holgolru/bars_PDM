add_executable(pdm_common_tests
    test_basic_types.cpp
    test_result.cpp
    test_dto_json.cpp)

target_link_libraries(pdm_common_tests PRIVATE
    pdm::common
    GTest::gtest_main
    pdm_warnings)

gtest_discover_tests(pdm_common_tests)
