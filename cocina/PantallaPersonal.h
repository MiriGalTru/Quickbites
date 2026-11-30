#pragma once
#include <QWidget>

class QTableWidget;
class QLineEdit;
class QComboBox;
class QStackedWidget;
class AvisoEnLinea;
class EstadoVacio;

// Cuentas del personal (RF-36): alta, edición, baja lógica y reactivación de
// Administración/Cocina y Repartidores. No se permite dar de baja la propia
// cuenta, al último administrador ni a un repartidor con pedidos en curso.
class PantallaPersonal : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaPersonal(QWidget *padre = nullptr);
    void setSesion(int idUsuario) { m_sesion = idUsuario; }
    void recargar();
private:
    void cambiarEstado(int id);
    QTableWidget *m_tabla;
    QLineEdit *m_buscar;
    QComboBox *m_rol;
    QComboBox *m_estado;
    QStackedWidget *m_estados;
    EstadoVacio *m_vacio;
    AvisoEnLinea *m_aviso;
    int m_sesion = 0;
};
