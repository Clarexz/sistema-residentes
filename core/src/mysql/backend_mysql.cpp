// Arma el Backend real: todos los servicios MySql* comparten la misma Conexion.
#include "mysql/servicios_mysql.h"

namespace sr::mysql {

std::shared_ptr<Backend> crearBackendMySql(std::shared_ptr<Conexion> c) {
    auto b = std::make_shared<Backend>();
    b->auth = std::make_unique<MySqlAuth>(c);
    b->usuarios = std::make_unique<MySqlUsuarios>(c);
    b->alumnos = std::make_unique<MySqlAlumnos>(c);
    b->asesores = std::make_unique<MySqlAsesores>(c);
    b->proyectos = std::make_unique<MySqlProyectos>(c);
    b->residencias = std::make_unique<MySqlResidencias>(c);
    b->documentos = std::make_unique<MySqlDocumentos>(c);
    b->evaluaciones = std::make_unique<MySqlEvaluaciones>(c);
    b->busqueda = std::make_unique<MySqlBusqueda>(c);
    b->reportes = std::make_unique<MySqlReportes>(c);
    b->panel = std::make_unique<MySqlPanel>(c);
    return b;
}

// v2. El panel se implementa en su propio PR (back/panel-mysql).
Result<ResumenPanel> MySqlPanel::resumen(const Sesion&, const std::string&) {
    return Result<ResumenPanel>::error(codigo::kNoImplementado,
                                       "El panel de inicio aún no está disponible con MySQL.");
}

Result<std::vector<AvanceMes>> MySqlPanel::avancePorMes(const Sesion&, const std::string&) {
    return Result<std::vector<AvanceMes>>::error(
        codigo::kNoImplementado, "El panel de inicio aún no está disponible con MySQL.");
}

}  // namespace sr::mysql
