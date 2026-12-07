// Escenario del asesor externo (reporte de Caleb sobre la 1.0.2), igual en los dos backends:
//   1. El administrador crea la cuenta del asesor de la empresa y lo registra como asesor
//      externo sin número de empleado (la pantalla no lo pide), ligado a esa cuenta.
//   2. Registra una propuesta del banco con su asesor interno y su asesor externo. Antes el
//      proyecto solo guardaba el interno.
//   3. Un proyecto no acepta los asesores con el tipo cambiado.
//   4. Asigna una residente con los asesores del proyecto; el asesor externo entra con su cuenta,
//      ve a su residente y la califica.
#pragma once

#include <gtest/gtest.h>

#include <string>

#include "sr/api.h"

namespace sr::prueba {

inline void probarAsesorExterno(Backend& b, const Sesion& admin) {
    const std::string periodo = "ENE-JUN 2027";
    const std::string tic = "Ingeniería en Tecnologías de la Información y Comunicaciones";

    // 1. Cuenta y registro del asesor externo, sin número de empleado.
    auto cuenta = b.usuarios->guardar(
        admin, {0, "qa.externo", "Ing. Óscar Externo Peña", Rol::AsesorExterno, true}, "Externo2027!");
    ASSERT_TRUE(cuenta.ok) << cuenta.mensaje;
    Asesor ext{0, "", "Ing. Óscar Externo Peña", TipoAsesor::Externo, "Grupo Industrial Reynosa",
               "oscar@grupo.example", "899 111 2233", cuenta.valor};
    auto eid = b.asesores->guardar(admin, ext);
    ASSERT_TRUE(eid.ok) << "un asesor externo se registra sin número de empleado: " << eid.mensaje;
    Asesor ext2{0, "", "Lic. Sin Cuenta Externa", TipoAsesor::Externo, "Grupo Industrial Reynosa",
                "", "", 0};
    auto eid2 = b.asesores->guardar(admin, ext2);
    ASSERT_TRUE(eid2.ok) << "dos externos sin número de empleado no chocan: " << eid2.mensaje;
    auto leido = b.asesores->obtener(admin, eid.valor);
    ASSERT_TRUE(leido.ok) << leido.mensaje;
    EXPECT_EQ(leido.valor.tipo, TipoAsesor::Externo);
    EXPECT_TRUE(leido.valor.numEmpleado.empty());
    EXPECT_EQ(leido.valor.usuarioId, cuenta.valor);

    auto iid = b.asesores->guardar(
        admin, {0, "", "Mtra. Interna Escenario", TipoAsesor::Interno, "Sistemas y Computación", "", "", 0});
    ASSERT_TRUE(iid.ok) << iid.mensaje;

    // 2. Propuesta con los dos asesores sugeridos.
    Proyecto p{0, "QA-EXT-01", "Portal de calidad", "", "Grupo Industrial Reynosa", tic, periodo,
               iid.valor, true};
    p.asesorExternoId = eid.valor;
    auto pid = b.proyectos->guardar(admin, p);
    ASSERT_TRUE(pid.ok) << pid.mensaje;
    auto guardado = b.proyectos->obtener(admin, pid.valor);
    ASSERT_TRUE(guardado.ok) << guardado.mensaje;
    EXPECT_EQ(guardado.valor.asesorId, iid.valor);
    EXPECT_EQ(guardado.valor.asesorExternoId, eid.valor) << "el proyecto guarda su asesor externo";

    // Se puede quitar y volver a poner al editar.
    guardado.valor.asesorExternoId = 0;
    ASSERT_TRUE(b.proyectos->guardar(admin, guardado.valor).ok);
    EXPECT_EQ(b.proyectos->obtener(admin, pid.valor).valor.asesorExternoId, 0);
    guardado.valor.asesorExternoId = eid.valor;
    ASSERT_TRUE(b.proyectos->guardar(admin, guardado.valor).ok);

    // 3. Tipos cambiados o asesores que no existen.
    Proyecto cruzado = guardado.valor;
    cruzado.asesorId = eid.valor;
    cruzado.asesorExternoId = iid.valor;
    EXPECT_EQ(b.proyectos->guardar(admin, cruzado).codigo, codigo::kDatosInvalidos);
    cruzado = guardado.valor;
    cruzado.asesorExternoId = iid.valor;
    EXPECT_EQ(b.proyectos->guardar(admin, cruzado).codigo, codigo::kDatosInvalidos);
    cruzado = guardado.valor;
    cruzado.asesorExternoId = 987654;
    EXPECT_EQ(b.proyectos->guardar(admin, cruzado).codigo, codigo::kNoEncontrado);
    EXPECT_EQ(b.proyectos->obtener(admin, pid.valor).valor.asesorExternoId, eid.valor)
        << "un intento rechazado no cambia el proyecto";

    // 4. Residente con los asesores del proyecto (como lo propone la pantalla al asignar).
    ASSERT_TRUE(b.alumnos->guardar(admin, {"23580301", "Ximena Escenario Externo", tic, "", ""}).ok);
    Residencia r;
    r.matricula = "23580301";
    r.proyectoId = pid.valor;
    r.asesorInternoId = guardado.valor.asesorId;
    r.asesorExternoId = guardado.valor.asesorExternoId;
    r.periodo = periodo;
    auto rid = b.residencias->guardar(admin, r);
    ASSERT_TRUE(rid.ok) << rid.mensaje;

    auto se = b.auth->iniciarSesion("qa.externo", "Externo2027!");
    ASSERT_TRUE(se.ok) << se.mensaje;
    EXPECT_EQ(se.valor.rol, Rol::AsesorExterno);
    EXPECT_EQ(se.valor.asesorId, eid.valor) << "la cuenta quedó ligada al asesor externo";
    FiltroSeguimiento fs;
    fs.periodo = periodo;
    auto suyas = b.residencias->buscar(se.valor, fs);
    ASSERT_TRUE(suyas.ok) << suyas.mensaje;
    ASSERT_EQ(suyas.valor.elementos.size(), 1u) << "el asesor externo ve a su residente";
    EXPECT_EQ(suyas.valor.elementos[0].matricula, "23580301");

    Evaluacion e;
    e.residenciaId = rid.valor;
    e.numero = 1;
    e.asesorId = eid.valor;
    e.calificacion = 92;
    auto ev = b.evaluaciones->registrar(se.valor, e);
    EXPECT_TRUE(ev.ok) << "el asesor externo califica a su residente: " << ev.mensaje;
}

}  // namespace sr::prueba
