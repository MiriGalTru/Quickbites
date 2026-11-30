#pragma once
#include <QWidget>

class CamposContacto;
class CamposDireccion;
class CamposNuevaContrasena;
class AvisoEnLinea;
class QPushButton;

// Registro público: solo crea cuentas de Cliente (RF-01).
class PantallaRegistro : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaRegistro(QWidget *padre = nullptr);
    void reiniciar();
signals:
    void cancelado();
    void cuentaCreada(const QString &correo);
private:
    void crearCuenta();
    CamposContacto *m_contacto;
    CamposDireccion *m_direccion;
    CamposNuevaContrasena *m_contrasena;
    AvisoEnLinea *m_aviso;
    QPushButton *m_crear;
};
