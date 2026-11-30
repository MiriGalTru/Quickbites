#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class Carrito;
class CamposDireccion;
class AvisoEnLinea;
class QButtonGroup;
class QRadioButton;
class QLabel;
class QVBoxLayout;
class QPushButton;
class QWidget;

// Confirmación y pago (RF-15 a RF-21): modalidad, dirección registrada u otra
// para este pedido, método de pago de lista cerrada, revalidación de
// disponibilidad y resumen previo con confirmar, regresar o cancelar.
class PantallaCheckout : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaCheckout(Carrito *carrito, QWidget *padre = nullptr);
    void setCliente(const UsuarioVista &cliente);
    void preparar();     // al entrar: reinicia selección y recalcula el resumen
signals:
    void regresar();
    void compraCancelada();
    void pedidoConfirmado(const PedidoVista &pedido);
private:
    void actualizarModalidad();
    void actualizarResumen();
    bool revalidarDisponibilidad();
    void confirmar();
    Modalidad modalidad() const;

    Carrito *m_carrito;
    UsuarioVista m_cliente;
    QButtonGroup *m_modalidad;
    QButtonGroup *m_pago;
    QWidget *m_seccionDireccion;
    QLabel *m_notaParaLlevar;
    QRadioButton *m_usarRegistrada;
    QRadioButton *m_usarOtra;
    QLabel *m_direccionRegistrada;
    CamposDireccion *m_otraDireccion;
    QVBoxLayout *m_productos;
    QLabel *m_subtotal;
    QLabel *m_envio;
    QLabel *m_total;
    QLabel *m_iva;
    AvisoEnLinea *m_aviso;
    QPushButton *m_confirmar;
    bool m_procesando = false;
};
