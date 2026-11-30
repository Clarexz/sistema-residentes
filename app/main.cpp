#include <QApplication>
#include <QMessageBox>

#include "nucleo/Estilo.h"
#include "nucleo/VentanaPrincipal.h"
#include "sr/api.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Sistema Residentes");
    QApplication::setOrganizationName("ITR");

    estilo::aplicar(app);

    // Fase 0: siempre el backend simulado. Leer config.ini (cargarConfig) llega con el
    // contrato v2; el login, en front/pantalla-login.
    auto backend = sr::crearBackend(sr::Config{});
    if (!backend.ok) {
        QMessageBox::critical(nullptr, "Sistema Residentes",
                              QString::fromStdString(backend.mensaje));
        return 1;
    }

    VentanaPrincipal ventana(backend.valor);
    ventana.show();
    return app.exec();
}
