#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class CamposContacto;
class CamposDireccion;
class CamposNuevaContrasena;
class CampoContrasena;
class FilaCampo;
class AvisoEnLinea;
class QPushButton;

// Mis datos: nombre, teléfono, correo y dirección; cambio de contraseña opcional
// que exige la contraseña actual (RF-04). Rechaza guardar sin cambios.
class PantallaMisDatos : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaMisDatos(QWidget *padre = nullptr);
    void cargar(const UsuarioVista &usuario);
signals:
    void datosGuardados(const UsuarioVista &usuario);
private:
    void guardar();
    UsuarioVista m_original;
    CamposContacto *m_contacto;
    CamposDireccion *m_direccion;
    CampoContrasena *m_actual;
    FilaCampo *m_filaActual;
    CamposNuevaContrasena *m_nueva;
    AvisoEnLinea *m_aviso;
    QPushButton *m_guardar;
};
