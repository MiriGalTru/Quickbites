#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class QStackedWidget;
class PantallaLogin;
class PantallaRegistro;
class MarcoAplicacion;
class MonitorInactividad;
class Carrito;
class PantallaMenu;
class PantallaCarrito;
class PantallaCheckout;
class PantallaRastreo;
class PantallaHistorialCliente;
class PantallaMisDatos;

// Módulo del Cliente dentro de la ventana única: acceso, registro y menú del cliente
// (Menú, Carrito, Rastrear pedido, Historial, Mis datos y Cerrar sesión).
class ModuloCliente : public QWidget
{
    Q_OBJECT
public:
    explicit ModuloCliente(QWidget *padre = nullptr);

    // Usados por la herramienta de capturas.
    void entrarVistaPrevia();
    void mostrarRegistro();
    void mostrarLogin();
    void irACheckout();
    MarcoAplicacion *marco() const { return m_marco; }
    Carrito *carrito() const { return m_carrito; }

    enum Seccion { Menu = 0, SeccionCarrito, Rastreo, Historial, MisDatos };

signals:
    void volverAlInicio();

public:

private:
    void iniciarSesion(const UsuarioVista &usuario);
    void cerrarSesion(bool porInactividad);
    void solicitarCierre();
    void actualizarInsignias();

    UsuarioVista m_usuario;
    Carrito *m_carrito;
    MonitorInactividad *m_inactividad;
    QStackedWidget *m_raiz;
    PantallaLogin *m_login;
    PantallaRegistro *m_registro;
    MarcoAplicacion *m_marco;
    QStackedWidget *m_compra;
    PantallaMenu *m_menu;
    PantallaCarrito *m_vistaCarrito;
    PantallaCheckout *m_checkout;
    PantallaRastreo *m_rastreo;
    PantallaHistorialCliente *m_historial;
    PantallaMisDatos *m_misDatos;
};
