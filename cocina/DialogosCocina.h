#pragma once
#include "ui/Dialogos.h"
#include "modelo/Vistas.h"

class QSpinBox;
class QPlainTextEdit;
class QListWidget;

// Aceptar comanda: exige un tiempo estimado de preparación mayor a 0 (RF-06).
class DialogoAceptarPedido : public DialogoBase
{
public:
    DialogoAceptarPedido(const PedidoVista &pedido, QWidget *padre = nullptr);
    int minutos() const;
private:
    QSpinBox *m_minutos;
};

// Cancelar comanda con motivo opcional.
class DialogoCancelarPedido : public DialogoBase
{
public:
    DialogoCancelarPedido(const PedidoVista &pedido, QWidget *padre = nullptr);
    QString motivo() const;
private:
    QPlainTextEdit *m_motivo;
};

// Asignar repartidor activo a un pedido a domicilio en estado Listo (RF-29).
class DialogoAsignarRepartidor : public DialogoBase
{
public:
    DialogoAsignarRepartidor(const PedidoVista &pedido, const QList<UsuarioVista> &repartidores, QWidget *padre = nullptr);
    UsuarioVista repartidor() const;
private:
    QListWidget *m_lista;
    QList<UsuarioVista> m_repartidores;
};
