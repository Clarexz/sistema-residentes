// Fábrica del backend. Fase 0: aquí se conectan las implementaciones Mock*
// (src/mock/) y, después, las MySql* (src/mysql/).
#include "sr/api.h"

namespace sr {

Result<std::shared_ptr<Backend>> crearBackend(const Config& config) {
    switch (config.modo) {
        case Config::Modo::Mock:
            return Result<std::shared_ptr<Backend>>::error(
                codigo::kNoImplementado, "El backend simulado todavía no está disponible.");
        case Config::Modo::MySql:
            return Result<std::shared_ptr<Backend>>::error(
                codigo::kNoImplementado, "La conexión a MySQL todavía no está disponible.");
    }
    return Result<std::shared_ptr<Backend>>::error(codigo::kInterno, "Modo de backend desconocido.");
}

}  // namespace sr
