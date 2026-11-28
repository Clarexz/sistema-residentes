// Estado agregado de las residencias para Seguimiento e Inicio (contrato v2).
// Funciones puras: Mock* y MySql* juntan los datos como pueden y calculan aquí,
// para que las dos respondan igual.
#pragma once

#include <string>
#include <vector>

#include "sr/api.h"

namespace sr::comun {

// Lo que hace falta saber de una residencia para resumirla.
struct DatosSeguimiento {
    Residencia residencia;
    std::string nombre;                     // del alumno
    std::string carrera;                    // del alumno
    std::vector<EntregaDocumento> ultimas;  // última versión de cada formato que tiene alguna
    std::vector<FechaActividad> fechas;     // las generales de su periodo y las propias
};

// Si la sesión puede ver esa residencia: un asesor solo las suyas (Sesion::asesorId) y un
// alumno solo la propia (su usuario es su matrícula). El permiso por rol se revisa aparte.
bool puedeVerResidencia(const Sesion& s, const Residencia& r);

// Regla de EstadoSeguimiento (ver sr/api.h).
EstadoSeguimiento estadoAgregado(const std::vector<TipoDocumento>& tipos,
                                 const std::vector<EntregaDocumento>& ultimas);

// `hoy` es "AAAA-MM-DD"; se pasa para poder probar con fechas fijas.
ResumenResidencia resumir(const DatosSeguimiento& d, const std::vector<TipoDocumento>& tipos,
                          const std::string& hoy);

// Texto (nombre o matrícula), periodo, estado, carrera y asesor. La paginación va aparte.
bool cumpleFiltro(const ResumenResidencia& r, const FiltroSeguimiento& f);

// Más días esperando primero; luego por nombre.
void ordenarSeguimiento(std::vector<ResumenResidencia>& filas);

// Calificaciones que faltan (una por asesor asignado) de evaluaciones que cierran entre hoy
// y dentro de 7 días. Con asesorId != 0 solo cuenta las de ese asesor.
int evaluacionesProximas(const std::vector<DatosSeguimiento>& datos,
                         const std::vector<Evaluacion>& evaluaciones, int64_t asesorId,
                         const std::string& hoy);

ResumenPanel resumirPanel(const std::vector<ResumenResidencia>& filas, int evaluacionesProximas);

// Un renglón por mes con alguna fecha límite de entrega, en orden. `generales` son las fechas
// generales del periodo (para que salgan los meses aunque no haya residencias).
std::vector<AvanceMes> avancePorMes(const std::vector<DatosSeguimiento>& datos,
                                    const std::vector<FechaActividad>& generales,
                                    const std::string& hoy);

}  // namespace sr::comun
