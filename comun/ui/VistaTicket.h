#pragma once
#include <QDialog>
#include <QFrame>
#include "modelo/Vistas.h"

class QVBoxLayout;

// Ticket digital del pedido (RF-21 / RF-24): folio, fecha, cliente, detalle con
// extras y notas, subtotal, envío, total, pago, modalidad y dirección.
class VistaTicket : public QFrame
{
public:
    explicit VistaTicket(QWidget *padre = nullptr);
    void mostrar(const PedidoVista &pedido);
private:
    QVBoxLayout *m_contenido;
};

class DialogoTicket : public QDialog
{
public:
    DialogoTicket(const PedidoVista &pedido, const QString &titulo, QWidget *padre = nullptr);
};
