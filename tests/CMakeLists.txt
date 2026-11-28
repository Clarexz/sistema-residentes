find_package(GTest CONFIG REQUIRED)

add_executable(sr_tests
    test_contrato.cpp
    test_permisos.cpp
)
target_link_libraries(sr_tests PRIVATE sr::core GTest::gtest GTest::gtest_main)
if(MSVC)
    target_compile_options(sr_tests PRIVATE /utf-8)
endif()

include(GoogleTest)
gtest_discover_tests(sr_tests)
