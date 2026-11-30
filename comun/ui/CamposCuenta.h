#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class QLineEdit;
class FilaCampo;
class CampoContrasena;

// Grupos de campos reutilizados por registro, Mis datos y alta de personal.
// validar() marca cada campo con su mensaje y enfoca el primero incorrecto.

class CamposContacto : public QWidget
{
public:
    explicit CamposContacto(QWidget *padre = nullptr);
    bool validar();
    void limpiarErrores();
    void setValores(const QString &nombre, const QString &correo, const QString &telefono);
    QString nombre() const;     // normalizado
    QString correo() const;     // en minúsculas
    QString telefono() const;
    void setErrorCorreo(const QString &mensaje);   // p. ej. correo duplicado
    QLineEdit *campoNombre() const { return m_nombre; }
private:
    QLineEdit *m_nombre, *m_correo, *m_telefono;
    FilaCampo *m_filaNombre, *m_filaCorreo, *m_filaTelefono;
};

class CamposDireccion : public QWidget
{
public:
    explicit CamposDireccion(QWidget *padre = nullptr);
    bool validar();
    void limpiarErrores();
    void setDireccion(const Direccion &d);
    Direccion direccion() const;   // normalizada
private:
    QLineEdit *m_calle, *m_colonia, *m_cp, *m_referencias;
    FilaCampo *m_filaCalle, *m_filaColonia, *m_filaCp, *m_filaReferencias;
};

// Nueva contraseña y su confirmación. En modo opcional, ambos vacíos = conservar.
class CamposNuevaContrasena : public QWidget
{
public:
    CamposNuevaContrasena(bool opcional, QWidget *padre = nullptr);
    bool validar();
    void limpiar();
    bool quiereCambiar() const;
    QString contrasena() const;
    CampoContrasena *campoNueva() const { return m_nueva; }
private:
    bool m_opcional;
    CampoContrasena *m_nueva, *m_confirmar;
    FilaCampo *m_filaNueva, *m_filaConfirmar;
};
