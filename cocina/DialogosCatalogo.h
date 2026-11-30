#pragma once
#include "ui/Dialogos.h"
#include "modelo/Vistas.h"

class QLineEdit;
class QComboBox;
class QPlainTextEdit;
class QCheckBox;
class FilaCampo;
class CamposContacto;
class CamposNuevaContrasena;

// Alta/edición de categoría: nombre único sin distinguir mayúsculas (RF-31).
class DialogoCategoria : public DialogoBase
{
public:
    DialogoCategoria(const CategoriaVista *existente, QWidget *padre = nullptr);
    CategoriaVista categoria() const { return m_resultado; }
private:
    void guardar();
    CategoriaVista m_resultado;
    QLineEdit *m_nombre;
    QComboBox *m_icono;
    QCheckBox *m_activa;
    FilaCampo *m_filaNombre;
};

// Alta/edición de platillo y asociación de sus extras (RF-32, RF-34).
class DialogoEdicionPlatillo : public DialogoBase
{
public:
    DialogoEdicionPlatillo(const PlatilloVista *existente, QWidget *padre = nullptr);
    PlatilloVista platillo() const { return m_resultado; }
private:
    void guardar();
    PlatilloVista m_resultado;
    QLineEdit *m_nombre;
    QComboBox *m_categoria;
    QPlainTextEdit *m_descripcion;
    QLineEdit *m_precio;
    QCheckBox *m_disponible;
    QList<QPair<QCheckBox *, int>> m_extras;
    FilaCampo *m_filaNombre, *m_filaCategoria, *m_filaDescripcion, *m_filaPrecio;
};

// Alta/edición de extra: nombre único y precio ≥ 0 (RF-33).
class DialogoExtra : public DialogoBase
{
public:
    DialogoExtra(const ExtraVista *existente, QWidget *padre = nullptr);
    ExtraVista extra() const { return m_resultado; }
private:
    void guardar();
    ExtraVista m_resultado;
    QLineEdit *m_nombre;
    QLineEdit *m_precio;
    QCheckBox *m_disponible;
    FilaCampo *m_filaNombre, *m_filaPrecio;
};

// Alta/edición de personal (Administración/Cocina o Repartidor). No se auto-registran (RF-36).
class DialogoPersonal : public DialogoBase
{
public:
    DialogoPersonal(const UsuarioVista *existente, int idSesion, QWidget *padre = nullptr);
    UsuarioVista usuario() const { return m_resultado; }
private:
    void guardar();
    void actualizarRol();
    UsuarioVista m_resultado;
    bool m_edicion;
    QComboBox *m_rol;
    CamposContacto *m_contacto;
    QLineEdit *m_vehiculo;
    FilaCampo *m_filaVehiculo;
    CamposNuevaContrasena *m_contrasena;
};
