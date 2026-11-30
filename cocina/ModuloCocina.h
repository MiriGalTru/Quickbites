#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class QStackedWidget;
class PantallaLogin;
class MarcoAplicacion;
class MonitorInactividad;
class PantallaPedidosCocina;
class PantallaCatalogo;
class PantallaPersonal;
class PantallaHistorialAdmin;
class PantallaReportes;

// Módulo de Administración/Cocina dentro de la ventana única (RF-25 a RF-36).
class ModuloCocina : public QWidget
{
    Q_OBJECT
public:
    explicit ModuloCocina(QWidget *padre = nullptr);
    enum Seccion { Pedidos = 0, Catalogo, Personal, Historial, Reportes };

    void mostrarLogin();
    void entrarVistaPrevia();
    MarcoAplicacion *marco() const { return m_marco; }
    void seleccionarPedidoEnEstado(EstadoPedido estado);
    void mostrarPestanaCatalogo(int indice);

signals:
    void volverAlInicio();

private:
    void iniciarSesion(const UsuarioVista &usuario);
    void cerrarSesion(bool porInactividad);

    UsuarioVista m_usuario;
    MonitorInactividad *m_inactividad;
    QStackedWidget *m_raiz;
    PantallaLogin *m_login;
    MarcoAplicacion *m_marco;
    PantallaPedidosCocina *m_pedidos;
    PantallaCatalogo *m_catalogo;
    PantallaPersonal *m_personal;
    PantallaHistorialAdmin *m_historial;
    PantallaReportes *m_reportes;
};
