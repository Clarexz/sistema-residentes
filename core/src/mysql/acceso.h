// Acceso por residencia en MySql* (RF-18, RNF-10): un alumno solo ve la suya y un asesor solo
// las que tiene asignadas, igual que comun::puedeVerResidencia en el mock. Las funciones
// consultan la base y lanzan sql::SQLException como las demás: se llaman dentro de protegido().
#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "comun/seguimiento.h"
#include "comun/validacion.h"
#include "mysql/conexion.h"
#include "sr/api.h"

namespace sr::mysql {

// La residencia, o std::nullopt si no existe.
std::optional<Residencia> leerResidenciaPorId(Conexion& c, int64_t residenciaId);

// Vacío si la sesión puede ver la residencia; si no, el error para regresar
// (no_encontrado si no existe, no_autorizado si es de alguien más).
template <class T>
std::optional<Result<T>> sinAccesoAResidencia(Conexion& c, const Sesion& s, int64_t residenciaId) {
    auto r = leerResidenciaPorId(c, residenciaId);
    if (!r) return comun::noEncontrado<T>("No se encontró la residencia.");
    if (!comun::puedeVerResidencia(s, *r)) return comun::sinPermiso<T>();
    return std::nullopt;
}

// Igual, para una entrega: se ve si se ve su residencia.
template <class T>
std::optional<Result<T>> sinAccesoAEntrega(Conexion& c, const Sesion& s, int64_t entregaId) {
    auto ps = c.preparar("SELECT residencia_id FROM entrega_documento WHERE id = ?");
    ps->setInt64(1, entregaId);
    std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
    if (!rs->next()) return comun::noEncontrado<T>("No se encontró la entrega.");
    return sinAccesoAResidencia<T>(c, s, rs->getInt64("residencia_id"));
}

}  // namespace sr::mysql
