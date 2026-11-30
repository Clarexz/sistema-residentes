#pragma once
#include <QMainWindow>
#include <memory>

#include "sr/api.h"

// Ventana principal. En este esqueleto solo arma el marco: sidebar marino a la izquierda y el
// área de trabajo a la derecha. Los módulos, la navegación y las pantallas llegan en
// front/ventana-principal (ver docs/plan-interfaz-qt.md).
class VentanaPrincipal : public QMainWindow {
    Q_OBJECT
public:
    explicit VentanaPrincipal(std::shared_ptr<sr::Backend> backend, QWidget* parent = nullptr);

private:
    std::shared_ptr<sr::Backend> backend_;
};
