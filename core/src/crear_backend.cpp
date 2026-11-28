// Fábrica del backend: elige Mock* (src/mock/) o MySql* (src/mysql/) según config.modo.
#include "mock/datos_mock.h"
#include "sr/api.h"

namespace sr {

Result<std::shared_ptr<Backend>> crearBackend(const Config& config) {
    try {
        switch (config.modo) {
            case Config::Modo::Mock:
                // Cada llamada arranca con los mismos datos de ejemplo.
                return Result<std::shared_ptr<Backend>>::exito(
                    mock::crearBackendMock(mock::crearDatosDeEjemplo()));
            case Config::Modo::MySql:
                return Result<std::shared_ptr<Backend>>::error(
                    codigo::kNoImplementado, "La conexión a MySQL todavía no está disponible.");
        }
    } catch (const std::exception&) {
        return Result<std::shared_ptr<Backend>>::error(codigo::kInterno,
                                                       "No se pudo iniciar el backend.");
    }
    return Result<std::shared_ptr<Backend>>::error(codigo::kInterno,
                                                   "Modo de backend desconocido.");
}

}  // namespace sr
