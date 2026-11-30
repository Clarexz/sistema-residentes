#include <QApplication>
#include <QCommandLineParser>
#include <QFileInfo>
#include <QMessageBox>
#include <QTimer>

#include "nucleo/Estilo.h"
#include "nucleo/VentanaPrincipal.h"
#include "sr/api.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Sistema Residentes");
    QApplication::setOrganizationName("ITR");
    estilo::aplicar(app);

    QCommandLineParser args;
    args.addHelpOption();
    // Mientras no existe la pantalla de login (front/pantalla-login), la sesión se abre con
    // un usuario del backend simulado. Ver los usuarios de prueba en CLAUDE.md.
    args.addOption({"usuario", "Usuario con el que se abre la sesión (provisional).", "usuario", "coordinacion"});
    args.addOption({"contrasena", "Contraseña de ese usuario (provisional).", "contrasena", "coord2026"});
    args.addOption({"config", "Ruta de config.ini.", "ruta", "config.ini"});
    args.addOption({"captura", "Guarda una imagen de cada pantalla en esta carpeta y sale.", "carpeta"});
    args.process(app);

    sr::Config config;
    if (QFileInfo::exists(args.value("config"))) {
        auto rc = sr::cargarConfig(args.value("config").toStdString());
        if (!rc.ok) {
            QMessageBox::critical(nullptr, "Sistema Residentes", QString::fromStdString(rc.mensaje));
            return 1;
        }
        config = rc.valor;
    }
    auto backend = sr::crearBackend(config);
    if (!backend.ok) {
        QMessageBox::critical(nullptr, "Sistema Residentes", QString::fromStdString(backend.mensaje));
        return 1;
    }

    auto sesion = backend.valor->auth->iniciarSesion(args.value("usuario").toStdString(),
                                                     args.value("contrasena").toStdString());
    if (!sesion.ok) {
        QMessageBox::critical(nullptr, "Iniciar sesión", QString::fromStdString(sesion.mensaje));
        return 1;
    }

    Contexto ctx;
    ctx.backend = backend.valor;
    ctx.sesion = sesion.valor;
    if (auto p = ctx.backend->panel->periodos(ctx.sesion); p.ok && !p.valor.vigente.empty())
        ctx.periodo = QString::fromStdString(p.valor.vigente);
    VentanaPrincipal ventana(std::move(ctx));
    QObject::connect(&ventana, &VentanaPrincipal::cerrarSesion, &app, &QApplication::quit);

    if (args.isSet("captura")) {
        ventana.resize(1440, 900);
        ventana.show();
        QTimer::singleShot(300, &ventana, [&] {
            ventana.capturarTodo(args.value("captura"));
            app.quit();
        });
        return app.exec();
    }

    ventana.show();
    return app.exec();
}
