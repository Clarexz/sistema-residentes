# Interfaz: Qt 6 Widgets (Said). Nunca escribe SQL: todo pasa por sr/api.h.
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Svg)
qt_standard_project_setup()

qt_add_executable(SistemaResidentes WIN32
    main.cpp
    nucleo/Estilo.h
    nucleo/Estilo.cpp
    nucleo/Iconos.h
    nucleo/Iconos.cpp
    nucleo/VentanaPrincipal.h
    nucleo/VentanaPrincipal.cpp
)

# Fuentes, íconos Lucide y la hoja de estilo van dentro del .exe (prefijo ":/").
file(GLOB SR_FUENTES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} recursos/fuentes/*.ttf)
file(GLOB SR_ICONOS  RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} recursos/iconos/*.svg)
qt_add_resources(SistemaResidentes "recursos"
    PREFIX "/"
    BASE recursos
    FILES ${SR_FUENTES} ${SR_ICONOS} recursos/estilo/claro.qss
)

target_include_directories(SistemaResidentes PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(SistemaResidentes PRIVATE sr::core Qt6::Widgets Qt6::Svg)

if(MSVC)
    target_compile_options(SistemaResidentes PRIVATE /W4 /utf-8)
endif()

# Para correrlo desde Visual Studio sin copiar DLL a mano.
if(WIN32)
    add_custom_command(TARGET SistemaResidentes POST_BUILD
        COMMAND Qt6::windeployqt --no-translations --no-system-d3d-compiler --no-opengl-sw
                $<TARGET_FILE:SistemaResidentes>
        COMMENT "Copiando las DLL de Qt junto al ejecutable")
endif()
