#include "mysql/acceso.h"

namespace sr::mysql {

std::optional<Residencia> leerResidenciaPorId(Conexion& c, int64_t residenciaId) {
    auto ps = c.preparar(
        "SELECT id, matricula, proyecto_id, asesor_interno_id, asesor_externo_id, periodo, "
        "etapa_actual FROM residencia WHERE id = ?");
    ps->setInt64(1, residenciaId);
    std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
    if (!rs->next()) return std::nullopt;
    return Residencia{rs->getInt64("id"),           texto(*rs, "matricula"),
                      rs->getInt64("proyecto_id"),  id(*rs, "asesor_interno_id"),
                      id(*rs, "asesor_externo_id"), texto(*rs, "periodo"),
                      texto(*rs, "etapa_actual")};
}

}  // namespace sr::mysql
