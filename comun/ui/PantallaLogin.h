#pragma once
#include <QWidget>
#include <QDateTime>
#include <QTimer>
#include "Componentes.h"

class QLineEdit;

struct TextosAcceso {
    QString modulo;       // «Cliente», «Administración/Cocina», «Repartidor»
    QString titular;      // frase grande del panel de marca
    QString descripcion;
    QStringList puntos;   // tres beneficios breves
    QStringList iconos;
    bool permiteRegistro = false;
};

// Inicio de sesión con correo y contraseña, común a los tres módulos (RF-02, RF-25, RF-37).
class PantallaLogin : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaLogin(const TextosAcceso &textos, QWidget *padre = nullptr);

    void reiniciar();                                    // limpia contraseña, avisos y estado ocupado
    void mostrarAviso(AvisoEnLinea::Tipo tipo, const QString &texto);
    void setCorreo(const QString &correo);
    void setOcupado(bool ocupado);                       // evita envíos repetidos
    void setBloqueadoHasta(const QDateTime &hasta);      // bloqueo temporal por intentos

signals:
    void accesoSolicitado(const QString &correo, const QString &contrasena);
    void registroSolicitado();
    void cambioDeModuloSolicitado();   // regresar a la pantalla de inicio

private:
    void intentarEntrar();
    void actualizarBloqueo();

    QLineEdit *m_correo;
    CampoContrasena *m_contrasena;
    AvisoEnLinea *m_aviso;
    QPushButton *m_entrar;
    QDateTime m_bloqueadoHasta;
    QTimer m_cuentaRegresiva;
    bool m_ocupado = false;
};
