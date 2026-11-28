find_package(GTest CONFIG REQUIRED)

add_executable(sr_tests
    test_comun.cpp
    test_contrato.cpp
    test_mock.cpp
    test_permisos.cpp
)
# Las pruebas de utilidades internas (sha256, validación) necesitan core/src.
target_include_directories(sr_tests PRIVATE ${PROJECT_SOURCE_DIR}/core/src)
target_link_libraries(sr_tests PRIVATE sr::core GTest::gtest GTest::gtest_main)
if(MSVC)
    target_compile_options(sr_tests PRIVATE /utf-8)
endif()

include(GoogleTest)
gtest_discover_tests(sr_tests)
