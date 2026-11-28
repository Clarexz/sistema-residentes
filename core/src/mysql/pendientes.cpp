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

struct AlumnosPendiente : IAlumnoService {
    Result<Pagina<Alumno>> buscar(const Sesion&, const Filtro&) override {
        return pendiente<Pagina<Alumno>>();
    }
    Result<Alumno> obtener(const Sesion&, const string&) override { return pendiente<Alumno>(); }
    Result<Vacio> guardar(const Sesion&, const Alumno&) override { return pendiente<Vacio>(); }
};

struct AsesoresPendiente : IAsesorService {
    Result<Pagina<Asesor>> buscar(const Sesion&, const Filtro&) override {
        return pendiente<Pagina<Asesor>>();
    }
    Result<Asesor> obtener(const Sesion&, int64_t) override { return pendiente<Asesor>(); }
    Result<int64_t> guardar(const Sesion&, const Asesor&) override { return pendiente<int64_t>(); }
};

struct ProyectosPendiente : IProyectoService {
    Result<Pagina<Proyecto>> buscar(const Sesion&, const Filtro&, bool) override {
        return pendiente<Pagina<Proyecto>>();
    }
    Result<Proyecto> obtener(const Sesion&, int64_t) override { return pendiente<Proyecto>(); }
    Result<int64_t> guardar(const Sesion&, const Proyecto&) override {
        return pendiente<int64_t>();
    }
};

struct ResidenciasPendiente : IResidenciaService {
    Result<vector<Residencia>> porAlumno(const Sesion&, const string&) override {
        return pendiente<vector<Residencia>>();
    }
    Result<Residencia> obtener(const Sesion&, int64_t) override { return pendiente<Residencia>(); }
    Result<int64_t> guardar(const Sesion&, const Residencia&) override {
        return pendiente<int64_t>();
    }
    Result<Vacio> cambiarEtapa(const Sesion&, int64_t, const string&) override {
        return pendiente<Vacio>();
    }
    Result<vector<FechaActividad>> fechas(const Sesion&, int64_t, const string&) override {
        return pendiente<vector<FechaActividad>>();
    }
    Result<int64_t> guardarFecha(const Sesion&, const FechaActividad&) override {
        return pendiente<int64_t>();
    }
};

struct DocumentosPendiente : IDocumentoService {
    Result<vector<TipoDocumento>> tipos(const Sesion&) override {
        return pendiente<vector<TipoDocumento>>();
    }
    Result<EntregaDocumento> subir(const Sesion&, int64_t, int64_t, const string&) override {
        return pendiente<EntregaDocumento>();
    }
    Result<vector<EntregaDocumento>> entregas(const Sesion&, int64_t) override {
        return pendiente<vector<EntregaDocumento>>();
    }
    Result<vector<TipoDocumento>> pendientes(const Sesion&, int64_t) override {
        return pendiente<vector<TipoDocumento>>();
    }
    Result<Vacio> cambiarEstado(const Sesion&, int64_t, EstadoDoc, const string&) override {
        return pendiente<Vacio>();
    }
    Result<vector<EntregaDocumento>> versiones(const Sesion&, int64_t, int64_t) override {
        return pendiente<vector<EntregaDocumento>>();
    }
    Result<vector<CambioEstado>> historial(const Sesion&, int64_t) override {
        return pendiente<vector<CambioEstado>>();
    }
    Result<string> rutaArchivo(const Sesion&, int64_t) override { return pendiente<string>(); }
};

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
    b->alumnos = std::make_unique<AlumnosPendiente>();
    b->asesores = std::make_unique<AsesoresPendiente>();
    b->proyectos = std::make_unique<ProyectosPendiente>();
    b->residencias = std::make_unique<ResidenciasPendiente>();
    b->documentos = std::make_unique<DocumentosPendiente>();
    b->evaluaciones = std::make_unique<EvaluacionesPendiente>();
    b->busqueda = std::make_unique<BusquedaPendiente>();
    b->reportes = std::make_unique<ReportesPendiente>();
    return b;
}

}  // namespace sr::mysql
