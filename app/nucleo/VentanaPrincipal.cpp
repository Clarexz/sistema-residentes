#include "nucleo/VentanaPrincipal.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

#include "nucleo/Estilo.h"
#include "nucleo/Iconos.h"

namespace {

QLabel* texto(const QString& t, const char* rol, QWidget* padre) {
    auto* l = new QLabel(t, padre);
    l->setProperty("rol", rol);
    l->setWordWrap(true);
    return l;
}

QFrame* armarSidebar(QWidget* padre) {
    auto* side = new QFrame(padre);
    side->setProperty("rol", "sidebar");
    side->setFixedWidth(240);

    auto* lay = new QVBoxLayout(side);
    lay->setContentsMargins(14, 22, 14, 22);
    lay->setSpacing(20);

    auto* marca = new QHBoxLayout;
    marca->setSpacing(10);
    auto* logo = texto("ITR", "logo", side);
    logo->setFixedSize(34, 34);
    logo->setAlignment(Qt::AlignCenter);
    auto* nombre = new QVBoxLayout;
    nombre->setSpacing(0);
    nombre->addWidget(texto("Residencias", "marcaTitulo", side));
    nombre->addWidget(texto("Tecnológico de Reynosa", "marcaSub", side));
    marca->addWidget(logo);
    marca->addLayout(nombre, 1);
    lay->addLayout(marca);
    lay->addStretch(1);
    return side;
}

}  // namespace

VentanaPrincipal::VentanaPrincipal(std::shared_ptr<sr::Backend> backend, QWidget* parent)
    : QMainWindow(parent), backend_(std::move(backend)) {
    setWindowTitle("Residencias ITR");
    setMinimumSize(1100, 700);
    resize(1440, 900);

    auto* central = new QWidget(this);
    central->setProperty("rol", "fondo");
    auto* raiz = new QHBoxLayout(central);
    raiz->setContentsMargins(20, 20, 20, 20);
    raiz->setSpacing(24);
    raiz->addWidget(armarSidebar(central));

    // Área de trabajo: por ahora una tarjeta que confirma que estilo, fuentes, íconos y
    // backend simulado cargaron.
    auto* area = new QVBoxLayout;
    area->setSpacing(22);
    area->addWidget(texto("Inicio", "tituloPantalla", central));
    area->addWidget(texto("El esqueleto de la interfaz está listo.", "subPantalla", central));

    auto* tarjeta = new QFrame(central);
    tarjeta->setProperty("rol", "tarjeta");
    auto* tl = new QHBoxLayout(tarjeta);
    tl->setContentsMargins(22, 22, 22, 22);
    tl->setSpacing(14);
    auto* ico = new QLabel(tarjeta);
    ico->setPixmap(iconos::pixmap("square-check-big", estilo::kMarino, 22, devicePixelRatioF()));
    auto* tt = new QVBoxLayout;
    tt->addWidget(texto("Backend simulado conectado", "tituloSeccion", tarjeta));
    tt->addWidget(texto(backend_ ? "Los 10 servicios del contrato responden con datos de ejemplo."
                                 : "No se pudo crear el backend.",
                        "subSeccion", tarjeta));
    tl->addWidget(ico, 0, Qt::AlignTop);
    tl->addLayout(tt, 1);
    area->addWidget(tarjeta);
    area->addStretch(1);
    raiz->addLayout(area, 1);

    setCentralWidget(central);
}
