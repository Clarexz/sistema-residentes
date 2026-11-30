#include "widgets/Formulario.h"

#include <QComboBox>
#include <QDateEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>

#include "widgets/Widgets.h"

Formulario::Formulario(const QString& titulo, const QString& sub, QList<Campo> campos, const QString& textoGuardar,
                       std::function<QString(const Valores&)> guardar, QWidget* padre)
    : QDialog(padre), campos_(std::move(campos)), guardar_(std::move(guardar)) {
    setWindowTitle(titulo);
    setProperty("rol", "dialogo");
    setMinimumWidth(460);
    auto* v = new QVBoxLayout(this);
    v->setContentsMargins(26, 24, 26, 22);
    v->setSpacing(6);
    v->addWidget(ui::etiqueta(titulo, "tituloSeccion", this));
    if (!sub.isEmpty()) v->addWidget(ui::etiqueta(sub, "sub", this));
    v->addSpacing(10);

    for (const auto& c : campos_) {
        v->addWidget(ui::etiqueta(c.etiqueta + (c.obligatorio ? "" : "  (opcional)"), "campoEti", this));
        QWidget* ed = nullptr;
        switch (c.tipo) {
            case Campo::Tipo::Opciones: {
                auto* cb = new QComboBox(this);
                for (const auto& [t, val] : c.opciones) cb->addItem(t, val);
                const int i = cb->findData(c.valor);
                if (i >= 0) cb->setCurrentIndex(i);
                ed = cb;
                break;
            }
            case Campo::Tipo::Fecha: {
                auto* de = new QDateEdit(this);
                de->setCalendarPopup(true);
                de->setDisplayFormat("d 'de' MMMM yyyy");
                const QDate d = QDate::fromString(c.valor, Qt::ISODate);
                de->setDate(d.isValid() ? d : QDate::currentDate());
                ed = de;
                break;
            }
            case Campo::Tipo::TextoLargo: {
                auto* te = new QPlainTextEdit(c.valor, this);
                te->setPlaceholderText(c.ayuda);
                te->setFixedHeight(90);
                ed = te;
                break;
            }
            default: {
                auto* le = new QLineEdit(c.valor, this);
                le->setPlaceholderText(c.ayuda);
                if (c.tipo == Campo::Tipo::Contrasena) le->setEchoMode(QLineEdit::Password);
                ed = le;
                break;
            }
        }
        ed->setProperty("rol", "campo");
        ed->setEnabled(!c.soloLectura);
        editores_[c.clave] = ed;
        v->addWidget(ed);
        auto* err = ui::etiqueta("", "error", this);
        err->hide();
        errores_[c.clave] = err;
        v->addWidget(err);
        v->addSpacing(6);
    }

    error_ = ui::etiqueta("", "errorCaja", this);
    error_->hide();
    v->addWidget(error_);
    v->addSpacing(8);
    auto* bb = new QHBoxLayout;
    bb->addStretch(1);
    auto* cancelar = ui::boton("Cancelar", "sec", {}, this);
    auto* ok = ui::boton(textoGuardar, "prim", {}, this);
    ok->setDefault(true);
    bb->addWidget(cancelar);
    bb->addWidget(ok);
    v->addLayout(bb);
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, &Formulario::intentar);
}

void Formulario::intentar() {
    Valores vals;
    bool faltan = false;
    for (const auto& c : campos_) {
        QWidget* ed = editores_[c.clave];
        QString val;
        if (auto* cb = qobject_cast<QComboBox*>(ed)) val = cb->currentData().toString();
        else if (auto* de = qobject_cast<QDateEdit*>(ed)) val = de->date().toString(Qt::ISODate);
        else if (auto* te = qobject_cast<QPlainTextEdit*>(ed)) val = te->toPlainText().trimmed();
        else if (auto* le = qobject_cast<QLineEdit*>(ed)) val = le->text().trimmed();
        vals[c.clave] = val;
        const bool vacio = c.obligatorio && val.isEmpty() && c.tipo != Campo::Tipo::Opciones;
        errores_[c.clave]->setText("Escribe " + c.etiqueta.toLower() + ".");
        errores_[c.clave]->setVisible(vacio);
        faltan |= vacio;
    }
    if (faltan) return;
    const QString err = guardar_(vals);
    if (!err.isEmpty()) {
        error_->setText(err);
        error_->show();
        return;
    }
    accept();
}
