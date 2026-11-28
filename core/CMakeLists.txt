# Backend: biblioteca nativa en C++20, sin Qt.
add_library(sr_core STATIC
    src/crear_backend.cpp
    src/permisos.cpp
    src/comun/sha256.cpp
    src/comun/texto.cpp
    src/comun/validacion.cpp
    src/mock/datos_mock.cpp
    src/mock/mock_personas.cpp
    src/mock/mock_seguimiento.cpp
    src/mock/mock_consulta.cpp
)
add_library(sr::core ALIAS sr_core)

target_include_directories(sr_core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_features(sr_core PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(sr_core PRIVATE /W4 /utf-8)
else()
    target_compile_options(sr_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Cuando se agregue la implementación MySQL (fase 1):
#   find_package(unofficial-mysql-connector-cpp CONFIG REQUIRED)
#   target_link_libraries(sr_core PRIVATE unofficial::mysql-connector-cpp::connector)
