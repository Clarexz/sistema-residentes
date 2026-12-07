#include "pantallas/catalogos/PantallaBanco.h"

#include <QPushButton>
#include <QVBoxLayout>
#include <map>

#include "nucleo/Estilo.h"
#include "nucleo/Paginas.h"
#include "widgets/Formulario.h"
#include "widgets/Widgets.h"

PantallaBanco::PantallaBanco(Contexto* ctx, QWidget* padre)
    : PantallaCatalogo(ctx, "Banco de proyectos",
                       "Propuestas de empresas (F31) y proyectos en curso. Al asignar un residente, la propuesta deja de estar libre.", padre) {
    agregarPildoras({{"Propuestas libres", "banco"}, {"Todos los proyectos", "todos"}});
    if (ctx_->puede(sr::Accion::EditarProyectos)) {
        auto* b = ui::boton("Registrar proyecto", "prim");
        connect(b, &QPushButton::clicked, this, [this] {
            sr::Proyecto p;
            p.periodo = ctx_->periodoStd();
            p.enBanco = true;
            editar(p, true);
        });
        ponerAccion(b);
    }
}

void PantallaBanco::llenar() {
    auto& be = *ctx_->backend;
    sr::Filtro f;
    f.texto = conv::s(texto());
    const bool soloBanco = valorPildora() == "banco";
    auto r = pag::todas(f, [&](const sr::Filtro& g) { return be.proyectos->buscar(ctx_->sesion, g, soloBanco); });
    if (!r.ok) {
        vacio("No se pudo cargar el banco", conv::q(r.mensaje));
        return;
    }
    std::map<int64_t, QString> asesores;
    sr::Filtro fa;
    if (auto ra = pag::todas(fa, [&](const sr::Filtro& g) { return be.asesores->buscar(ctx_->sesion, g); }); ra.ok)
        for (const auto& a : ra.valor.elementos) asesores[a.id] = conv::nombreCorto(conv::q(a.nombre));

    for (const auto& p : r.valor.elementos) {
        QList<QWidget*> acc;
        if (ctx_->puede(sr::Accion::EditarProyectos)) {
            auto* b = ui::boton("Ver detalle", "sec");
            const sr::Proyecto copia = p;
            connect(b, &QPushButton::clicked, this, [this, copia] { editar(copia, false); });
            acc << b;
        }
        // Un proyecto puede tener más de un residente: al asignar el primero deja de estar libre
        // y desde "Todos los proyectos" se le agregan los demás.
        if (ctx_->puede(sr::Accion::AsignarAsesores)) {
            auto* b = ui::boton(p.enBanco ? "Asignar residente" : "Agregar residente", p.enBanco ? "prim" : "sec");
            const sr::Proyecto copia = p;
            connect(b, &QPushButton::clicked, this, [this, copia] { asignar(copia); });
            acc << b;
        }
        auto* clave = ui::etiqueta(conv::q(p.clave), "claveProyecto");
        clave->setFixedWidth(92);
        clave->setAlignment(Qt::AlignCenter);
        lista()->addWidget(fila(clave, conv::q(p.titulo), conv::q(p.empresa),
                                {{"Carrera", conv::carreraCorta(p.carreraRequerida)},
                                 {"Asesor interno", p.asesorId ? asesores[p.asesorId] : QStringLiteral("Sin asesor")},
                                 {"Asesor externo", p.asesorExternoId ? asesores[p.asesorExternoId] : QStringLiteral("Sin asesor")},
                                 {"Periodo", conv::periodoBonito(conv::q(p.periodo))}},
                                acc, new ui::EtiquetaEstado(p.enBanco ? "Libre" : "En curso", p.enBanco ? "ok" : "pend")));
    }
    ponerConteo(conv::plural(int(r.valor.elementos.size()), "proyecto", "proyectos"));
    if (r.valor.elementos.empty())
        vacio(valorPildora() == "banco" ? "No hay propuestas libres" : "No hay proyectos",
              "Registra la propuesta que entregó la empresa en el formato F31.");
}

void PantallaBanco::editar(const sr::Proyecto& p, bool nuevo) {
    QList<std::pair<QString, QString>> internos{{"Sin asesor", "0"}}, externos{{"Sin asesor", "0"}};
    sr::Filtro fa;
    if (auto ra = pag::todas(fa, [&](const sr::Filtro& g) { return ctx_->backend->asesores->buscar(ctx_->sesion, g); }); ra.ok)
        for (const auto& a : ra.valor.elementos) {
            const QString nombre = a.tipo == sr::TipoAsesor::Externo && !a.departamento.empty()
                                       ? conv::q(a.nombre) + " · " + conv::q(a.departamento)
                                       : conv::q(a.nombre);
            (a.tipo == sr::TipoAsesor::Interno ? internos : externos).append({nombre, QString::number(a.id)});
        }
    QList<Campo> campos = {
        {"clave", "Clave", Campo::Tipo::Texto, conv::q(p.clave), true, "Ej.: P-2026-031"},
        {"titulo", "Título del proyecto", Campo::Tipo::Texto, conv::q(p.titulo), true},
        {"empresa", "Empresa", Campo::Tipo::Texto, conv::q(p.empresa), true},
        {"objetivo", "Objetivo", Campo::Tipo::TextoLargo, conv::q(p.objetivo), false, "Qué debe lograr el residente"},
        {"carrera", "Carrera requerida", Campo::Tipo::Opciones, conv::q(p.carreraRequerida), true, {},
         {{"Ingeniería Industrial", "Ingeniería Industrial"},
          {"Ingeniería en TIC", "Ingeniería en Tecnologías de la Información y Comunicaciones"}}},
        {"asesor", "Asesor interno sugerido", Campo::Tipo::Opciones, QString::number(p.asesorId), false, {}, internos},
        {"externo", "Asesor externo sugerido (de la empresa)", Campo::Tipo::Opciones, QString::number(p.asesorExternoId), false, {},
         externos},
    };
    Formulario f(nuevo ? "Registrar proyecto" : "Proyecto " + conv::q(p.clave), conv::periodoBonito(conv::q(p.periodo)), campos,
                 nuevo ? "Registrar" : "Guardar cambios",
                 [this, p](const Formulario::Valores& v) -> QString {
                     sr::Proyecto x = p;
                     x.clave = conv::s(v["clave"]);
                     x.titulo = conv::s(v["titulo"]);
                     x.empresa = conv::s(v["empresa"]);
                     x.objetivo = conv::s(v["objetivo"]);
                     x.carreraRequerida = conv::s(v["carrera"]);
                     x.asesorId = v["asesor"].toLongLong();
                     x.asesorExternoId = v["externo"].toLongLong();
                     auto r = ctx_->backend->proyectos->guardar(ctx_->sesion, x);
                     return r.ok ? QString() : conv::q(r.mensaje);
                 },
                 this);
    if (f.exec() == QDialog::Accepted) {
        emit aviso("Proyecto guardado.");
        recargar();
    }
}

void PantallaBanco::asignar(const sr::Proyecto& p) {
    auto& be = *ctx_->backend;
    QList<std::pair<QString, QString>> alumnos, internos{{"Sin asignar", "0"}}, externos{{"Sin asignar", "0"}};
    sr::Filtro f;
    if (auto ra = pag::todas(f, [&](const sr::Filtro& g) { return be.alumnos->buscar(ctx_->sesion, g); }); ra.ok)
        for (const auto& a : ra.valor.elementos) {
            auto res = be.residencias->porAlumno(ctx_->sesion, a.matricula);
            const bool libre = res.ok && std::none_of(res.valor.begin(), res.valor.end(),
                                                      [&](auto& x) { return x.periodo == p.periodo; });
            if (libre && a.carrera == p.carreraRequerida)
                alumnos.append({conv::q(a.nombre) + " · " + conv::q(a.matricula), conv::q(a.matricula)});
        }
    if (auto ra = pag::todas(f, [&](const sr::Filtro& g) { return be.asesores->buscar(ctx_->sesion, g); }); ra.ok)
        for (const auto& a : ra.valor.elementos)
            (a.tipo == sr::TipoAsesor::Interno ? internos : externos).append({conv::q(a.nombre), QString::number(a.id)});
    if (alumnos.isEmpty()) {
        emit aviso("No hay estudiantes de " + conv::carreraCorta(p.carreraRequerida) + " sin residencia este periodo.");
        return;
    }
    QList<Campo> campos = {
        {"alumno", "Residente", Campo::Tipo::Opciones, {}, true, {}, alumnos},
        {"interno", "Asesor interno", Campo::Tipo::Opciones, QString::number(p.asesorId), false, {}, internos},
        {"externo", "Asesor externo (de la empresa)", Campo::Tipo::Opciones, QString::number(p.asesorExternoId), false, {}, externos},
    };
    Formulario d("Asignar residente", conv::q(p.clave) + " · " + conv::q(p.titulo), campos, "Asignar",
                 [this, p](const Formulario::Valores& v) -> QString {
                     sr::Residencia r;
                     r.matricula = conv::s(v["alumno"]);
                     r.proyectoId = p.id;
                     r.asesorInternoId = v["interno"].toLongLong();
                     r.asesorExternoId = v["externo"].toLongLong();
                     r.periodo = p.periodo;
                     r.etapaActual = "Asignación";
                     auto res = ctx_->backend->residencias->guardar(ctx_->sesion, r);
                     return res.ok ? QString() : conv::q(res.mensaje);
                 },
                 this);
    if (d.exec() == QDialog::Accepted) {
        emit aviso("Residente asignado.");
        emit datosCambiaron();
        recargar();
    }
}
