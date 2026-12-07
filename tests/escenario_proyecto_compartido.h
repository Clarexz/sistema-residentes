// Escenario que reportó el cliente (v1.0.1), igual en los dos backends:
//   1. El administrador registra a dos estudiantes (Daniela y Nadia) y una propuesta del banco.
//   2. Les asigna a las dos el mismo proyecto.
//   3. El proyecto seguía como "Libre" y aparecía en "Propuestas libres".
//   4. Daniela entraba con su cuenta y no veía ningún proyecto.
#pragma once

#include <gtest/gtest.h>

#include <algorithm>

#include "sr/api.h"

namespace sr::prueba {

inline void probarProyectoCompartido(Backend& b, const Sesion& admin) {
    const std::string periodo = "AGO-DIC 2026";
    const std::string tic = "Ingeniería en Tecnologías de la Información y Comunicaciones";
    ASSERT_TRUE(b.alumnos->guardar(admin, {"22580201", "Daniela Treviño Ruiz", tic, "", ""}).ok);
    ASSERT_TRUE(b.alumnos->guardar(admin, {"22580202", "Nadia Cavazos Leal", tic, "", ""}).ok);
    auto pid = b.proyectos->guardar(
        admin, {0, "BP-2026-31", "Portal de proveedores", "", "Grupo Reynosa", tic, periodo, 0, true});
    ASSERT_TRUE(pid.ok) << pid.mensaje;

    auto enLibres = [&] {
        Filtro f;
        f.porPagina = 500;
        auto r = b.proyectos->buscar(admin, f, true);
        EXPECT_TRUE(r.ok) << r.mensaje;
        return std::any_of(r.valor.elementos.begin(), r.valor.elementos.end(),
                           [&](const Proyecto& p) { return p.id == pid.valor; });
    };
    EXPECT_TRUE(enLibres()) << "recién registrado, está libre";

    // Las dos estudiantes en el mismo proyecto (residencia en equipo).
    for (const char* m : {"22580201", "22580202"}) {
        Residencia r;
        r.matricula = m;
        r.proyectoId = pid.valor;
        r.periodo = periodo;
        auto g = b.residencias->guardar(admin, r);
        ASSERT_TRUE(g.ok) << m << ": " << g.mensaje;
    }

    auto p = b.proyectos->obtener(admin, pid.valor);
    ASSERT_TRUE(p.ok) << p.mensaje;
    EXPECT_FALSE(p.valor.enBanco) << "con residentes asignados ya no es una propuesta libre";
    EXPECT_FALSE(enLibres()) << "no debe salir en Propuestas libres";
    Filtro todos;
    todos.porPagina = 500;
    auto t = b.proyectos->buscar(admin, todos, false);
    ASSERT_TRUE(t.ok);
    EXPECT_TRUE(std::any_of(t.valor.elementos.begin(), t.valor.elementos.end(),
                            [&](const Proyecto& x) { return x.id == pid.valor; }))
        << "sí sale en Todos los proyectos";

    // Cuenta de alumno con un nombre de usuario que no es su número de control: antes se
    // aceptaba y la alumna entraba sin ver nada, porque su residencia se busca por matrícula.
    Usuario malo{0, "daniela", "Daniela Treviño Ruiz", Rol::Alumno, true};
    EXPECT_EQ(b.usuarios->guardar(admin, malo, "daniela2026").codigo, codigo::kDatosInvalidos);
    Usuario sinAlumno{0, "22589999", "Nadie", Rol::Alumno, true};
    EXPECT_EQ(b.usuarios->guardar(admin, sinAlumno, "nadie2026").codigo, codigo::kDatosInvalidos)
        << "el número de control debe ser de un estudiante registrado";

    Usuario bueno{0, "22580201", "Daniela Treviño Ruiz", Rol::Alumno, true};
    auto u = b.usuarios->guardar(admin, bueno, "daniela2026");
    ASSERT_TRUE(u.ok) << u.mensaje;

    auto s = b.auth->iniciarSesion("22580201", "daniela2026");
    ASSERT_TRUE(s.ok) << s.mensaje;
    FiltroSeguimiento fs;
    fs.periodo = periodo;
    auto suyas = b.residencias->buscar(s.valor, fs);
    ASSERT_TRUE(suyas.ok) << suyas.mensaje;
    ASSERT_EQ(suyas.valor.elementos.size(), 1u) << "Daniela ve su residencia y solo la suya";
    EXPECT_EQ(suyas.valor.elementos[0].matricula, "22580201");
    auto r = b.residencias->obtener(s.valor, suyas.valor.elementos[0].residenciaId);
    ASSERT_TRUE(r.ok) << r.mensaje;
    auto suProyecto = b.proyectos->obtener(s.valor, r.valor.proyectoId);
    ASSERT_TRUE(suProyecto.ok) << suProyecto.mensaje;
    EXPECT_EQ(suProyecto.valor.titulo, "Portal de proveedores");
}

}  // namespace sr::prueba
