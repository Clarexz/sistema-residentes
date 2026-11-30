#pragma once
// Formulario genérico para altas y cambios (estudiantes, asesores, proyectos, fechas, usuarios).
// Cada campo lleva su etiqueta visible; el error del backend (Result::mensaje) se muestra arriba
// de los botones, y la validación de obligatorios bajo cada campo (RNF-01).
#include <QDialog>
#include <QMap>
#include <QVariant>
#include <functional>

class QLabel;
class QVBoxLayout;

struct Campo {
    enum class Tipo { Texto, Opciones, Fecha, Contrasena, TextoLargo };
    QString clave;
    QString etiqueta;
    Tipo tipo = Tipo::Texto;
    QString valor;  // inicial (en Opciones, el valor de la opción elegida)
    bool obligatorio = true;
    QString ayuda;  // texto bajo el campo o placeholder
    QList<std::pair<QString, QString>> opciones;  // (texto, valor)
    bool soloLectura = false;
};

class Formulario : public QDialog {
    Q_OBJECT
public:
    using Valores = QMap<QString, QString>;
    // `guardar` regresa vacío si salió bien o el mensaje de error para mostrar.
    Formulario(const QString& titulo, const QString& sub, QList<Campo> campos, const QString& textoGuardar,
               std::function<QString(const Valores&)> guardar, QWidget* padre = nullptr);

private:
    QList<Campo> campos_;
    QMap<QString, QWidget*> editores_;
    QMap<QString, QLabel*> errores_;
    QLabel* error_;
    std::function<QString(const Valores&)> guardar_;
    void intentar();
};
