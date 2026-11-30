#pragma once
#include "ui/Dialogos.h"
#include "modelo/Carrito.h"

class QCheckBox;
class QPlainTextEdit;
class SelectorCantidad;

// Personalización de un platillo: extras, cantidad y notas (RF-08, RF-09).
// El precio se recalcula en vivo con la misma clase que usa el carrito.
class DialogoPlatillo : public DialogoBase
{
public:
    DialogoPlatillo(const PlatilloVista &platillo, const QList<ExtraVista> &extras, QWidget *padre = nullptr);
    LineaCarrito linea() const;
    void mostrarError(const QString &texto);
private:
    void recalcular();
    PlatilloVista m_platillo;
    QList<QPair<QCheckBox *, ExtraVista>> m_extras;
    SelectorCantidad *m_cantidad;
    QPlainTextEdit *m_notas;
    QLabel *m_contador;
    QLabel *m_unitario;
    QLabel *m_subtotal;
    QPushButton *m_agregar;
};
