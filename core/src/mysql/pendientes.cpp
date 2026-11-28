// Servicios MySql* que todavía no existen: responden `no_implementado` para que la
// interfaz muestre un mensaje en vez de fallar. Cada PR de backend reemplaza uno.
#include "mysql/servicios_mysql.h"

namespace sr::mysql {
namespace {

template <class T>
Result<T> pendiente() {
    return Result<T>::error(codigo::kNoImplementado,
                            "Esta función todavía no está disponible con la base de datos real.");
}

using std::string;
using std::vector;

struct EvaluacionesPendiente : IEvaluacionService {
    Result<vector<Evaluacion>> porResidencia(const Sesion&, int64_t) override {
        return pendiente<vector<Evaluacion>>();
    }
    Result<int64_t> registrar(const Sesion&, const Evaluacion&) override {
        return pendiente<int64_t>();
    }
};

struct BusquedaPendiente : IBusquedaService {
    Result<vector<ResultadoBusqueda>> buscar(const Sesion&, const string&) override {
        return pendiente<vector<ResultadoBusqueda>>();
    }
};

struct ReportesPendiente : IReporteService {
    Result<TablaReporte> generar(const Sesion&, TipoReporte, const string&) override {
        return pendiente<TablaReporte>();
    }
};

}  // namespace

std::shared_ptr<Backend> crearBackendMySql(std::shared_ptr<Conexion> c) {
    auto b = std::make_shared<Backend>();
    b->auth = std::make_unique<MySqlAuth>(c);
    b->usuarios = std::make_unique<MySqlUsuarios>(c);
    b->alumnos = std::make_unique<MySqlAlumnos>(c);
    b->asesores = std::make_unique<MySqlAsesores>(c);
    b->proyectos = std::make_unique<MySqlProyectos>(c);
    b->residencias = std::make_unique<MySqlResidencias>(c);
    b->documentos = std::make_unique<MySqlDocumentos>(c);
    b->evaluaciones = std::make_unique<EvaluacionesPendiente>();
    b->busqueda = std::make_unique<BusquedaPendiente>();
    b->reportes = std::make_unique<ReportesPendiente>();
    return b;
}

}  // namespace sr::mysql
