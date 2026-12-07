#include "pantallas/catalogos/PantallaEstudiantes.h"

#include <QPushButton>
#include <QVBoxLayout>

#include "nucleo/Estilo.h"
#include "nucleo/Paginas.h"
#include "widgets/Formulario.h"
#include "widgets/Widgets.h"

namespace {
const QList<std::pair<QString, QString>> kCarreras = {
    {"Ingeniería Industrial", "Ingeniería Industrial"},
    {"Ingeniería en TIC", "Ingeniería en Tecnologías de la Información y Comunicaciones"}};
}

PantallaEstudiantes::PantallaEstudiantes(Contexto* ctx, QWidget* padre)
    : PantallaCatalogo(ctx, "Estudiantes", "Los alumnos registrados para hacer su residencia. Pulsa uno para corregir sus datos.", padre) {
    agregarPildoras({{"Todas las carreras", ""}, {"Ing. Industrial", "Industrial"}, {"Ing. en TIC", "Tecnolog"}});
    if (ctx_->puede(sr::Accion::EditarAlumnos)) {
        auto* b = ui::boton("Registrar estudiante", "prim");
        connect(b, &QPushButton::clicked, this, [this] { editar({}, true); });
        ponerAccion(b);
    }
}

void PantallaEstudiantes::llenar() {
    sr::Filtro f;
    f.texto = conv::s(texto());
    auto r = pag::todas(f, [&](const sr::Filtro& g) { return ctx_->backend->alumnos->buscar(ctx_->sesion, g); });
    if (!r.ok) {
        vacio("No se pudo cargar la lista", conv::q(r.mensaje));
        return;
    }
    int n = 0;
    for (const auto& a : r.valor.elementos) {
        if (!valorPildora().isEmpty() && !conv::q(a.carrera).contains(valorPildora())) continue;
        ++n;
        const QString nombre = conv::q(a.nombre);
        QList<QWidget*> acc;
        if (ctx_->puede(sr::Accion::EditarAlumnos)) {
            auto* b = ui::boton("Editar", "sec");
            const sr::Alumno copia = a;
            connect(b, &QPushButton::clicked, this, [this, copia] { editar(copia, false); });
            acc << b;
        }
        auto res = ctx_->backend->residencias->porAlumno(ctx_->sesion, a.matricula);
        if (res.ok && !res.valor.empty()) {
            auto* b = ui::boton("Ver expediente", "osc");
            const int64_t id = res.valor.back().id;
            connect(b, &QPushButton::clicked, this, [this, id] { emit abrirSeguimiento({sr::EstadoSeguimiento::Todos, id, false}); });
            acc << b;
        }
        // Un asesor solo ve sus residencias: de los demás estudiantes no sabe si ya tienen una.
        const bool conResidencia = res.ok && !res.valor.empty();
        QWidget* estado = nullptr;
        if (ctx_->puede(sr::Accion::AsignarAsesores))
            estado = new ui::EtiquetaEstado(conResidencia ? "Con residencia" : "Sin residencia", conResidencia ? "ok" : "pend");
        else if (conResidencia)
            estado = new ui::EtiquetaEstado("Tu residente", "ok");
        lista()->addWidget(fila(new ui::Iniciales(conv::iniciales(nombre), 42, estilo::kSup2, estilo::kMarino, nullptr, estilo::kBorde),
                                nombre, conv::q(a.matricula) + " · " + conv::carreraCorta(a.carrera),
                                {{"Correo", conv::q(a.correo)}, {"Teléfono", conv::q(a.telefono)}}, acc, estado));
    }
    ponerConteo(conv::plural(n, "estudiante", "estudiantes"));
    if (n == 0) vacio("No hay estudiantes con ese filtro", "Prueba con otro nombre o número de control, o registra uno nuevo.");
}

void PantallaEstudiantes::editar(const sr::Alumno& a, bool nuevo) {
    QList<Campo> campos = {
        {"matricula", "Número de control", Campo::Tipo::Texto, conv::q(a.matricula), true, "Ej.: 21580123", {}, !nuevo},
        {"nombre", "Nombre completo", Campo::Tipo::Texto, conv::q(a.nombre), true, "Nombre y apellidos"},
        {"carrera", "Carrera", Campo::Tipo::Opciones, conv::q(a.carrera), true, {}, kCarreras},
        {"correo", "Correo institucional", Campo::Tipo::Texto, conv::q(a.correo), false, "l21580123@reynosa.tecnm.mx"},
        {"telefono", "Teléfono", Campo::Tipo::Texto, conv::q(a.telefono), false, "10 dígitos"},
    };
    Formulario f(nuevo ? "Registrar estudiante" : "Editar estudiante",
                 nuevo ? "Después podrás asignarle un proyecto desde el Banco de proyectos." : QString(), campos,
                 nuevo ? "Registrar" : "Guardar cambios",
                 [this, nuevo](const Formulario::Valores& v) -> QString {
                     sr::Alumno x;
                     x.matricula = conv::s(v["matricula"]);
                     // guardar() da de alta o cambia según exista el número de control: al
                     // registrar uno que ya existe se reemplazarían los datos del otro estudiante.
                     if (nuevo) {
                         auto ya = ctx_->backend->alumnos->obtener(ctx_->sesion, x.matricula);
                         if (ya.ok)
                             return "Ya está registrado el número de control " + conv::q(ya.valor.matricula) + " (" +
                                    conv::q(ya.valor.nombre) + "). Búscalo en la lista y usa Editar para cambiar sus datos.";
                     }
                     x.nombre = conv::s(v["nombre"]);
                     x.carrera = conv::s(v["carrera"]);
                     x.correo = conv::s(v["correo"]);
                     x.telefono = conv::s(v["telefono"]);
                     auto r = ctx_->backend->alumnos->guardar(ctx_->sesion, x);
                     return r.ok ? QString() : conv::q(r.mensaje);
                 },
                 this);
    if (f.exec() == QDialog::Accepted) {
        emit aviso(nuevo ? "Estudiante registrado." : "Cambios guardados.");
        recargar();
    }
}
