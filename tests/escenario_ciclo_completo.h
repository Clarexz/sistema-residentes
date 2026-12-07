// Escenarios de punta a punta entre roles, iguales en los dos backends (plan de QA, fase 2).
//
// Las pruebas de cada servicio revisan una operación con datos ya preparados. Estos escenarios
// siguen el camino real: lo que un rol captura, otro rol lo tiene que ver al entrar con su propia
// cuenta. Así se habrían visto los dos errores que reportó el cliente en la 1.0.1.
//
// Cada escenario crea sus propios datos con claves que no chocan con las de ejemplo del mock, así
// que sirven con el backend simulado (que ya trae datos) y con una base recién instalada.
#pragma once

#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>

#include "sr/api.h"

namespace sr::prueba {

namespace ciclo {

inline constexpr const char* kPeriodo = "ENE-JUN 2027";
inline constexpr const char* kTic = "Ingeniería en Tecnologías de la Información y Comunicaciones";
inline constexpr const char* kIndustrial = "Ingeniería Industrial";

inline Sesion entrar(Backend& b, const std::string& u, const std::string& c) {
    auto r = b.auth->iniciarSesion(u, c);
    EXPECT_TRUE(r.ok) << u << ": " << r.mensaje;
    return r.valor;
}

inline int64_t formato(Backend& b, const Sesion& s, const std::string& clave) {
    auto t = b.documentos->tipos(s);
    EXPECT_TRUE(t.ok) << t.mensaje;
    for (const auto& x : t.valor)
        if (x.clave == clave) return x.id;
    ADD_FAILURE() << "no existe el formato " << clave;
    return 0;
}

inline std::vector<ResumenResidencia> seguimiento(Backend& b, const Sesion& s,
                                                  EstadoSeguimiento e = EstadoSeguimiento::Todos) {
    FiltroSeguimiento f;
    f.periodo = kPeriodo;
    f.estado = e;
    f.base.porPagina = 200;
    auto r = b.residencias->buscar(s, f);
    EXPECT_TRUE(r.ok) << r.mensaje;
    return r.valor.elementos;
}

inline bool contieneMatricula(const std::vector<ResumenResidencia>& v, const std::string& m) {
    return std::any_of(v.begin(), v.end(), [&](const ResumenResidencia& r) { return r.matricula == m; });
}

// Archivo temporal para cargar como documento. Se borra al salir del escenario.
struct ArchivoTemporal {
    std::filesystem::path ruta;
    explicit ArchivoTemporal(const std::string& nombre, const std::string& contenido) {
        ruta = std::filesystem::temp_directory_path() / nombre;
        std::ofstream(ruta, std::ios::binary) << contenido;
    }
    ~ArchivoTemporal() {
        std::error_code ec;
        std::filesystem::remove(ruta, ec);
    }
    std::string str() const { return ruta.string(); }
};

// Lo que el administrador da de alta al empezar el periodo, como lo haría desde las pantallas:
// cuentas, asesores sin número de empleado (la pantalla ya no lo pide), estudiantes, un proyecto
// del banco y la asignación. Regresa los ids que usan los escenarios.
struct Altas {
    int64_t asesorInterno = 0, asesorExterno = 0, otroInterno = 0;
    int64_t proyecto = 0, residenciaAna = 0, residenciaBeto = 0;
    int64_t f37 = 0, f24 = 0;
};

inline Altas darDeAlta(Backend& b, const Sesion& admin) {
    Altas x;
    // Cuentas de personal. Cada asesor entra con su cuenta y se liga al registrar al asesor.
    auto coord = b.usuarios->guardar(admin, {0, "qa.coord", "Coordinación QA", Rol::Coordinacion, true}, "coordqa2027");
    EXPECT_TRUE(coord.ok) << coord.mensaje;
    auto ui = b.usuarios->guardar(admin, {0, "qa.interno", "Irma Interna", Rol::AsesorInterno, true}, "internoqa2027");
    EXPECT_TRUE(ui.ok) << ui.mensaje;
    auto ue = b.usuarios->guardar(admin, {0, "qa.externo", "Ernesto Externo", Rol::AsesorExterno, true}, "externoqa2027");
    EXPECT_TRUE(ue.ok) << ue.mensaje;
    auto uo = b.usuarios->guardar(admin, {0, "qa.otro", "Óscar Otro", Rol::AsesorInterno, true}, "otroqa2027");
    EXPECT_TRUE(uo.ok) << uo.mensaje;

    Asesor interno{0, "", "Irma Interna", TipoAsesor::Interno, "Sistemas y Computación", "", "", ui.valor};
    auto ai = b.asesores->guardar(admin, interno);
    EXPECT_TRUE(ai.ok) << "asesor interno sin número de empleado: " << ai.mensaje;
    x.asesorInterno = ai.valor;
    Asesor externo{0, "", "Ernesto Externo", TipoAsesor::Externo, "Maquiladora del Norte", "", "", ue.valor};
    auto ae = b.asesores->guardar(admin, externo);
    EXPECT_TRUE(ae.ok) << ae.mensaje;
    x.asesorExterno = ae.valor;
    Asesor otro{0, "", "Óscar Otro", TipoAsesor::Interno, "Industrial", "", "", uo.valor};
    auto ao = b.asesores->guardar(admin, otro);
    EXPECT_TRUE(ao.ok) << ao.mensaje;
    x.otroInterno = ao.valor;

    // Estudiantes y sus cuentas (usuario = número de control).
    EXPECT_TRUE(b.alumnos->guardar(admin, {"23580001", "Ana QA Treviño", kTic, "l23580001@reynosa.tecnm.mx", ""}).ok);
    EXPECT_TRUE(b.alumnos->guardar(admin, {"23580002", "Beto QA Garza", kTic, "", ""}).ok);
    EXPECT_TRUE(b.usuarios->guardar(admin, {0, "23580001", "Ana QA Treviño", Rol::Alumno, true}, "anaqa2027").ok);
    EXPECT_TRUE(b.usuarios->guardar(admin, {0, "23580002", "Beto QA Garza", Rol::Alumno, true}, "betoqa2027").ok);

    // Propuesta del banco y asignación: Ana con Irma y Ernesto; Beto con Óscar.
    auto p = b.proyectos->guardar(admin, {0, "QA-2027-01", "Tablero de producción", "Medir OEE",
                                          "Maquiladora del Norte", kTic, kPeriodo, x.asesorInterno, true});
    EXPECT_TRUE(p.ok) << p.mensaje;
    x.proyecto = p.valor;
    auto ra = b.residencias->guardar(admin, {0, "23580001", x.proyecto, x.asesorInterno, x.asesorExterno, kPeriodo, ""});
    EXPECT_TRUE(ra.ok) << ra.mensaje;
    x.residenciaAna = ra.valor;
    auto p2 = b.proyectos->guardar(admin, {0, "QA-2027-02", "Inventario RFID", "", "Grupo Reynosa", kTic, kPeriodo, 0, true});
    EXPECT_TRUE(p2.ok) << p2.mensaje;
    auto rb = b.residencias->guardar(admin, {0, "23580002", p2.valor, x.otroInterno, 0, kPeriodo, ""});
    EXPECT_TRUE(rb.ok) << rb.mensaje;
    x.residenciaBeto = rb.valor;

    x.f37 = formato(b, admin, "F37");
    x.f24 = formato(b, admin, "F24");
    // Fechas generales del periodo: entrega del F37 (ya pasó) y cierre de la 1.ª evaluación.
    EXPECT_TRUE(b.residencias->guardarFecha(admin, {0, 0, kPeriodo, "entrega", "2026-12-01", "Reporte preliminar", x.f37, 0}).ok);
    EXPECT_TRUE(b.residencias->guardarFecha(admin, {0, 0, kPeriodo, "evaluación", "2027-03-20", "Primera evaluación", 0, 1}).ok);
    return x;
}

}  // namespace ciclo

// Ciclo de un periodo con los cinco roles: alta → alumno ve y entrega → coordinación revisa y
// pide correcciones → alumno corrige → coordinación completa → asesores califican → reportes.
inline void probarCicloCompleto(Backend& b, const Sesion& admin) {
    using namespace ciclo;
    const Altas x = darDeAlta(b, admin);
    if (::testing::Test::HasFailure()) return;

    // --- El proyecto asignado ya no es propuesta libre, en ninguna vista. ---
    auto p = b.proyectos->obtener(admin, x.proyecto);
    ASSERT_TRUE(p.ok);
    EXPECT_FALSE(p.valor.enBanco);

    // --- Alumna: entra con su número de control y ve su residencia, proyecto y fechas. ---
    Sesion ana = entrar(b, "23580001", "anaqa2027");
    EXPECT_EQ(ana.rol, Rol::Alumno);
    auto pers = b.panel->periodos(ana);
    ASSERT_TRUE(pers.ok) << pers.mensaje;
    EXPECT_EQ(pers.valor.lista, std::vector<std::string>{kPeriodo}) << "solo el periodo de su residencia";
    EXPECT_EQ(pers.valor.vigente, kPeriodo);
    auto suyas = seguimiento(b, ana);
    ASSERT_EQ(suyas.size(), 1u) << "Ana ve su residencia y solo la suya";
    EXPECT_EQ(suyas[0].residenciaId, x.residenciaAna);
    EXPECT_EQ(suyas[0].estado, EstadoSeguimiento::SinEntregar);
    auto res = b.residencias->obtener(ana, x.residenciaAna);
    ASSERT_TRUE(res.ok) << res.mensaje;
    auto proy = b.proyectos->obtener(ana, res.valor.proyectoId);
    ASSERT_TRUE(proy.ok) << proy.mensaje;
    EXPECT_EQ(proy.valor.titulo, "Tablero de producción");
    auto fechas = b.residencias->fechas(ana, x.residenciaAna, "");
    ASSERT_TRUE(fechas.ok) << fechas.mensaje;
    EXPECT_EQ(fechas.valor.size(), 2u) << "ve las fechas generales de su periodo";
    auto pend = b.documentos->pendientes(ana, x.residenciaAna);
    ASSERT_TRUE(pend.ok) << pend.mensaje;
    EXPECT_TRUE(std::any_of(pend.valor.begin(), pend.valor.end(), [&](const TipoDocumento& t) { return t.id == x.f37; }))
        << "el F37 le aparece pendiente";

    // --- Asesores: cada uno entra y ve a su residente (y no a los de otros). ---
    Sesion irma = entrar(b, "qa.interno", "internoqa2027");
    EXPECT_EQ(irma.asesorId, x.asesorInterno) << "la cuenta quedó ligada al asesor";
    auto deIrma = seguimiento(b, irma);
    EXPECT_TRUE(contieneMatricula(deIrma, "23580001"));
    EXPECT_FALSE(contieneMatricula(deIrma, "23580002"));
    Sesion ernesto = entrar(b, "qa.externo", "externoqa2027");
    EXPECT_EQ(ernesto.asesorId, x.asesorExterno);
    EXPECT_TRUE(contieneMatricula(seguimiento(b, ernesto), "23580001"));
    Sesion oscar = entrar(b, "qa.otro", "otroqa2027");
    auto deOscar = seguimiento(b, oscar);
    EXPECT_TRUE(contieneMatricula(deOscar, "23580002"));
    EXPECT_FALSE(contieneMatricula(deOscar, "23580001"));

    // --- Coordinación: ve a los dos. ---
    Sesion coord = entrar(b, "qa.coord", "coordqa2027");
    auto todas = seguimiento(b, coord);
    EXPECT_TRUE(contieneMatricula(todas, "23580001"));
    EXPECT_TRUE(contieneMatricula(todas, "23580002"));
    for (const auto& r : todas)
        if (r.matricula == "23580001") EXPECT_TRUE(r.atrasado) << "la fecha del F37 (2026-12-01) ya pasó y no hay entrega";

    // --- Ana entrega el F37. ---
    ArchivoTemporal archivo("qa_reporte_preliminar.pdf", "%PDF-1.4 reporte preliminar de Ana");
    auto v1 = b.documentos->subir(ana, x.residenciaAna, x.f37, archivo.str());
    ASSERT_TRUE(v1.ok) << v1.mensaje;
    EXPECT_EQ(v1.valor.estado, EstadoDoc::Entregado);
    EXPECT_EQ(v1.valor.subidoPor, ana.usuarioId);

    // Coordinación lo ve por revisar, en la lista y en Inicio.
    auto porRevisar = seguimiento(b, coord, EstadoSeguimiento::PorRevisar);
    ASSERT_TRUE(contieneMatricula(porRevisar, "23580001")) << "lo que sube el alumno le aparece a coordinación";
    auto panel = b.panel->resumen(coord, kPeriodo);
    ASSERT_TRUE(panel.ok);
    EXPECT_GE(panel.valor.documentosPorRevisar, 1);
    // El asesor también lo ve, para leerlo.
    auto entIrma = b.documentos->entregas(irma, x.residenciaAna);
    ASSERT_TRUE(entIrma.ok) << entIrma.mensaje;
    EXPECT_EQ(entIrma.valor.size(), 1u);

    // --- Coordinación pide correcciones; Ana lo ve y sube la versión 2. ---
    ASSERT_TRUE(b.documentos->cambiarEstado(coord, v1.valor.id, EstadoDoc::EnRevision, "").ok);
    auto cc = b.documentos->cambiarEstado(coord, v1.valor.id, EstadoDoc::ConCorrecciones, "Falta el cronograma");
    ASSERT_TRUE(cc.ok) << cc.mensaje;
    auto deAna = seguimiento(b, ana);
    ASSERT_EQ(deAna.size(), 1u);
    EXPECT_EQ(deAna[0].estado, EstadoSeguimiento::ConCorrecciones);
    auto hist = b.documentos->historial(ana, v1.valor.id);
    ASSERT_TRUE(hist.ok) << hist.mensaje;
    EXPECT_TRUE(std::any_of(hist.valor.begin(), hist.valor.end(),
                            [](const CambioEstado& c) { return c.observaciones == "Falta el cronograma"; }))
        << "la alumna ve qué debe corregir";
    ArchivoTemporal archivo2("qa_reporte_preliminar_v2.pdf", "%PDF-1.4 reporte preliminar corregido");
    auto v2 = b.documentos->subir(ana, x.residenciaAna, x.f37, archivo2.str());
    ASSERT_TRUE(v2.ok) << v2.mensaje;
    EXPECT_EQ(v2.valor.version, 2);
    auto vers = b.documentos->versiones(coord, x.residenciaAna, x.f37);
    ASSERT_TRUE(vers.ok);
    EXPECT_EQ(vers.valor.size(), 2u) << "se conservan las dos versiones (RF-19)";
    EXPECT_FALSE(b.documentos->cambiarEstado(coord, v1.valor.id, EstadoDoc::Completado, "").ok)
        << "la versión vieja ya no cambia de estado";
    ASSERT_TRUE(b.documentos->cambiarEstado(coord, v2.valor.id, EstadoDoc::Completado, "").ok);
    EXPECT_FALSE(b.documentos->subir(ana, x.residenciaAna, x.f37, archivo2.str()).ok)
        << "un formato completado no acepta otra versión";
    auto ruta = b.documentos->rutaArchivo(ana, v2.valor.id);
    EXPECT_TRUE(ruta.ok) << "la alumna puede abrir su propio archivo: " << ruta.mensaje;

    // --- Etapa: coordinación la cambia y la alumna la ve. ---
    ASSERT_TRUE(b.residencias->cambiarEtapa(coord, x.residenciaAna, "Desarrollo").ok);
    EXPECT_EQ(seguimiento(b, ana)[0].etapaActual, "Desarrollo");

    // --- Evaluaciones: cada asesor califica a su nombre; nadie más puede. ---
    EXPECT_TRUE(b.evaluaciones->registrar(irma, {0, x.residenciaAna, 1, x.asesorInterno, 92, "Buen avance", ""}).ok);
    EXPECT_TRUE(b.evaluaciones->registrar(ernesto, {0, x.residenciaAna, 1, x.asesorExterno, 88, "", ""}).ok);
    EXPECT_FALSE(b.evaluaciones->registrar(irma, {0, x.residenciaAna, 1, x.asesorExterno, 100, "", ""}).ok)
        << "Irma no califica a nombre de Ernesto";
    EXPECT_FALSE(b.evaluaciones->registrar(oscar, {0, x.residenciaAna, 2, x.otroInterno, 100, "", ""}).ok)
        << "un asesor que no es de la residencia no califica";
    EXPECT_FALSE(b.evaluaciones->registrar(coord, {0, x.residenciaAna, 2, x.asesorInterno, 100, "", ""}).ok)
        << "coordinación no califica";
    EXPECT_FALSE(b.evaluaciones->registrar(ana, {0, x.residenciaAna, 2, x.asesorInterno, 100, "", ""}).ok)
        << "la alumna no se califica";
    EXPECT_FALSE(b.evaluaciones->registrar(irma, {0, x.residenciaAna, 1, x.asesorInterno, 95, "", ""}).ok)
        << "la misma evaluación no se registra dos veces";
    auto evAna = b.evaluaciones->porResidencia(ana, x.residenciaAna);
    ASSERT_TRUE(evAna.ok) << evAna.mensaje;
    EXPECT_EQ(evAna.valor.size(), 2u) << "la alumna ve sus calificaciones";

    // --- Reportes y búsqueda: lo capturado aparece. ---
    auto rep = b.reportes->generar(coord, TipoReporte::Alumnos, kPeriodo);
    ASSERT_TRUE(rep.ok) << rep.mensaje;
    EXPECT_TRUE(std::any_of(rep.valor.filas.begin(), rep.valor.filas.end(),
                            [](const std::vector<std::string>& f) { return !f.empty() && f[0] == "23580001"; }));
    auto bus = b.busqueda->buscar(coord, "Ana QA");
    ASSERT_TRUE(bus.ok);
    EXPECT_FALSE(bus.valor.empty());
    for (TipoReporte t : {TipoReporte::Alumnos, TipoReporte::Proyectos, TipoReporte::Documentos, TipoReporte::Avances}) {
        EXPECT_FALSE(b.reportes->generar(ana, t, kPeriodo).ok) << "la alumna no genera reportes";
        EXPECT_FALSE(b.reportes->generar(irma, t, kPeriodo).ok) << "el asesor no genera reportes";
    }
}

// Lo de un alumno no lo ve ni lo cambia otro alumno, ni un asesor que no es el suyo (RF-18, RNF-10).
// Se prueba por el backend, no por la pantalla: la pantalla solo ofrece lo propio, pero el
// contrato dice que el backend vuelve a validar cada llamada.
inline void probarAislamientoEntreRoles(Backend& b, const Sesion& admin) {
    using namespace ciclo;
    const Altas x = darDeAlta(b, admin);
    if (::testing::Test::HasFailure()) return;
    ArchivoTemporal archivo("qa_aislamiento.pdf", "%PDF-1.4 de Ana");
    Sesion ana = entrar(b, "23580001", "anaqa2027");
    auto e = b.documentos->subir(ana, x.residenciaAna, x.f37, archivo.str());
    ASSERT_TRUE(e.ok) << e.mensaje;
    ASSERT_TRUE(b.evaluaciones->registrar(admin, {0, x.residenciaAna, 1, x.asesorInterno, 90, "", ""}).ok);
    ASSERT_TRUE(b.residencias->guardarFecha(admin, {0, x.residenciaAna, "", "actividad", "2027-04-01", "Visita a la empresa de Ana", 0, 0}).ok);

    struct Quien {
        const char* nombre;
        Sesion s;
    };
    const Quien ajenos[] = {{"Beto (otro alumno)", entrar(b, "23580002", "betoqa2027")},
                            {"Óscar (asesor de otro)", entrar(b, "qa.otro", "otroqa2027")}};
    for (const auto& q : ajenos) {
        SCOPED_TRACE(q.nombre);
        const Sesion& s = q.s;
        EXPECT_FALSE(b.residencias->obtener(s, x.residenciaAna).ok) << "obtener";
        auto pa = b.residencias->porAlumno(s, "23580001");
        EXPECT_TRUE(!pa.ok || pa.valor.empty()) << "porAlumno";
        auto fe = b.residencias->fechas(s, x.residenciaAna, "");
        EXPECT_TRUE(!fe.ok || std::none_of(fe.valor.begin(), fe.valor.end(), [](const FechaActividad& f) {
                        return f.residenciaId != 0;
                    })) << "fechas propias de otra residencia";
        EXPECT_FALSE(b.documentos->entregas(s, x.residenciaAna).ok) << "entregas";
        EXPECT_FALSE(b.documentos->pendientes(s, x.residenciaAna).ok) << "pendientes";
        auto ve = b.documentos->versiones(s, x.residenciaAna, x.f37);
        EXPECT_TRUE(!ve.ok || ve.valor.empty()) << "versiones";
        EXPECT_FALSE(b.documentos->historial(s, e.valor.id).ok) << "historial";
        EXPECT_FALSE(b.documentos->rutaArchivo(s, e.valor.id).ok) << "abrir el archivo";
        EXPECT_FALSE(b.evaluaciones->porResidencia(s, x.residenciaAna).ok) << "calificaciones";
        auto bus = b.busqueda->buscar(s, "Ana QA");
        ASSERT_TRUE(bus.ok);
        // Los asesores ven el catálogo de estudiantes (VerAlumnos); los documentos, solo de los suyos.
        EXPECT_TRUE(std::none_of(bus.valor.begin(), bus.valor.end(), [&](const ResultadoBusqueda& r) {
            return r.tipo == ResultadoBusqueda::Tipo::Documento ||
                   (s.rol == Rol::Alumno && r.tipo == ResultadoBusqueda::Tipo::Alumno);
        })) << "la búsqueda no muestra documentos (ni, a un alumno, datos) de otro estudiante";
    }
    // Beto no puede cargar un documento en la residencia de Ana.
    Sesion beto = entrar(b, "23580002", "betoqa2027");
    ArchivoTemporal ajeno("qa_ajeno.pdf", "%PDF-1.4 de Beto");
    EXPECT_FALSE(b.documentos->subir(beto, x.residenciaAna, x.f24, ajeno.str()).ok)
        << "un alumno no carga documentos en la residencia de otro";
    auto ent = b.documentos->entregas(admin, x.residenciaAna);
    ASSERT_TRUE(ent.ok);
    EXPECT_EQ(ent.valor.size(), 1u) << "la residencia de Ana sigue con solo su documento";
}

// Cuentas: lo que pasa entre que el administrador crea una cuenta y la persona entra.
inline void probarCuentas(Backend& b, const Sesion& admin) {
    using namespace ciclo;
    const Altas x = darDeAlta(b, admin);
    if (::testing::Test::HasFailure()) return;

    // Una cuenta de asesor sin ligar entra, pero no ve residencias; al ligarla ya las ve.
    auto u = b.usuarios->guardar(admin, {0, "qa.sinligar", "Sin Ligar", Rol::AsesorInterno, true}, "sinligar2027");
    ASSERT_TRUE(u.ok) << u.mensaje;
    Sesion sin = entrar(b, "qa.sinligar", "sinligar2027");
    EXPECT_EQ(sin.asesorId, 0);
    EXPECT_TRUE(seguimiento(b, sin).empty());
    auto irma = b.asesores->obtener(admin, x.asesorInterno);
    ASSERT_TRUE(irma.ok);
    Asesor otraVez = irma.valor;
    otraVez.usuarioId = u.valor;
    EXPECT_EQ(b.asesores->guardar(admin, otraVez).ok, true) << "se puede cambiar la cuenta de un asesor";
    Sesion ahora = entrar(b, "qa.sinligar", "sinligar2027");
    EXPECT_EQ(ahora.asesorId, x.asesorInterno);
    EXPECT_TRUE(contieneMatricula(seguimiento(b, ahora), "23580001"));
    Sesion vieja = entrar(b, "qa.interno", "internoqa2027");
    EXPECT_EQ(vieja.asesorId, 0) << "la cuenta anterior quedó sin asesor";

    // Un alumno cambia su contraseña y entra con la nueva.
    Sesion ana = entrar(b, "23580001", "anaqa2027");
    EXPECT_TRUE(b.auth->cambiarContrasena(ana, "anaqa2027", "nuevaAna2027").ok);
    EXPECT_FALSE(b.auth->iniciarSesion("23580001", "anaqa2027").ok);
    EXPECT_TRUE(b.auth->iniciarSesion("23580001", "nuevaAna2027").ok);

    // Desactivada no entra; con espacios alrededor del usuario sí entra (se recorta).
    Pagina<Usuario> todos = b.usuarios->buscar(admin, {"23580002", 1, 50}).valor;
    ASSERT_EQ(todos.elementos.size(), 1u);
    EXPECT_TRUE(b.auth->iniciarSesion(" 23580002 ", "betoqa2027").ok);
    ASSERT_TRUE(b.usuarios->desactivar(admin, todos.elementos[0].id).ok);
    EXPECT_FALSE(b.auth->iniciarSesion("23580002", "betoqa2027").ok);

    // Bloqueo tras cinco intentos y desbloqueo del administrador.
    for (int i = 0; i < 5; ++i) b.auth->iniciarSesion("qa.coord", "mala");
    EXPECT_EQ(b.auth->iniciarSesion("qa.coord", "coordqa2027").codigo, codigo::kCuentaBloqueada);
    auto c = b.usuarios->buscar(admin, {"qa.coord", 1, 50}).valor.elementos;
    ASSERT_EQ(c.size(), 1u);
    ASSERT_TRUE(b.usuarios->restablecerContrasena(admin, c[0].id, "coordqa2028").ok);
    EXPECT_TRUE(b.auth->iniciarSesion("qa.coord", "coordqa2028").ok);

    // Un usuario de otro rol no puede administrar usuarios ni capturar catálogos.
    Sesion coord = entrar(b, "qa.coord", "coordqa2028");
    EXPECT_FALSE(b.usuarios->guardar(coord, {0, "qa.colado", "Colado", Rol::Administrador, true}, "colado2027").ok);
    Sesion irmaNueva = entrar(b, "qa.sinligar", "sinligar2027");
    EXPECT_FALSE(b.alumnos->guardar(irmaNueva, {"23580009", "X", kTic, "", ""}).ok);
    EXPECT_FALSE(b.proyectos->guardar(irmaNueva, {0, "QA-X", "X", "", "", kTic, kPeriodo, 0, true}).ok);
    EXPECT_FALSE(b.residencias->guardar(ana, {0, "23580001", x.proyecto, 0, 0, "AGO-DIC 2027", ""}).ok);
}

}  // namespace sr::prueba
