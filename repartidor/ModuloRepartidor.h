#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class QStackedWidget;
class PantallaLogin;
class MarcoAplicacion;
class MonitorInactividad;
class PantallaEntregas;
class PantallaHistorialEntregas;

// Módulo del Repartidor dentro de la ventana única (RF-37 a RF-42).
class ModuloRepartidor : public QWidget
{
    Q_OBJECT
public:
    explicit ModuloRepartidor(QWidget *padre = nullptr);
    void mostrarLogin();
    void entrarVistaPrevia();
    MarcoAplicacion *marco() const { return m_marco; }
signals:
    void volverAlInicio();
private:
    void iniciarSesion(const UsuarioVista &usuario);
    void cerrarSesion(bool porInactividad);
    MonitorInactividad *m_inactividad;
    QStackedWidget *m_raiz;
    PantallaLogin *m_login;
    MarcoAplicacion *m_marco;
    PantallaEntregas *m_entregas;
    PantallaHistorialEntregas *m_historial;
};
