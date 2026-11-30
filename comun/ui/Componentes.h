#pragma once
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QToolButton>
#include <QAbstractButton>
#include <QStringList>
#include "modelo/Vistas.h"

class QVBoxLayout;
class QHBoxLayout;
class QSpinBox;
class QScrollArea;

enum class TipoBoton { Primario, Secundario, Peligro, Fantasma, Enlace };

QPushButton *crearBoton(const QString &texto, TipoBoton tipo = TipoBoton::Secundario,
                        const QString &icono = QString(), QWidget *padre = nullptr);
// Botón solo con icono: siempre lleva tooltip y nombre accesible.
QToolButton *crearBotonIcono(const QString &icono, const QString &ayuda, QWidget *padre = nullptr,
                             const QColor &color = QColor());
// Botón Actualizar como icono de recarga (preferencia acordada).
QToolButton *crearBotonActualizar(const QString &ayuda, QWidget *padre = nullptr);
QLabel *crearEtiqueta(const QString &texto, const QString &estilo, QWidget *padre = nullptr);
QLabel *crearIcono(const QString &icono, const QColor &color, int lado, QWidget *padre = nullptr);
QFrame *crearSeparador(QWidget *padre = nullptr);
QScrollArea *envolverEnScroll(QWidget *contenido, QWidget *padre = nullptr);
void repulir(QWidget *w);
void marcarError(QWidget *campo, bool error);

// Contenedor blanco con borde suave.
class Tarjeta : public QFrame
{
public:
    explicit Tarjeta(QWidget *padre = nullptr, int margen = 20, int espacio = 12);
    QVBoxLayout *contenido() const { return m_contenido; }
private:
    QVBoxLayout *m_contenido;
};

// Píldora de color para el estado del pedido u otros estados.
class InsigniaEstado : public QLabel
{
public:
    explicit InsigniaEstado(QWidget *padre = nullptr);
    void setEstado(EstadoPedido estado);
    void setPersonalizada(const QString &texto, const char *fondo, const char *colorTexto);
};

// Título y subtítulo de página con zona de acciones a la derecha.
class EncabezadoPagina : public QWidget
{
public:
    EncabezadoPagina(const QString &titulo, const QString &subtitulo, QWidget *padre = nullptr);
    QHBoxLayout *acciones() const { return m_acciones; }
    void setSubtitulo(const QString &texto);
private:
    QLabel *m_subtitulo;
    QHBoxLayout *m_acciones;
};

// Estado vacío, sin resultados o de error, con acción opcional.
class EstadoVacio : public QWidget
{
public:
    EstadoVacio(const QString &icono, const QString &titulo, const QString &texto, QWidget *padre = nullptr);
    void setContenido(const QString &icono, const QString &titulo, const QString &texto);
    QPushButton *agregarAccion(const QString &texto, TipoBoton tipo = TipoBoton::Primario);
private:
    QLabel *m_icono;
    QLabel *m_titulo;
    QLabel *m_texto;
    QHBoxLayout *m_acciones;
};

// Mensaje en línea dentro de formularios y paneles; nunca se muestra éxito si falló.
class AvisoEnLinea : public QLabel
{
public:
    enum Tipo { Error, Exito, Info, Alerta };
    explicit AvisoEnLinea(QWidget *padre = nullptr);
    void mostrar(Tipo tipo, const QString &texto);
    void ocultar();
};

// Etiqueta + control + ayuda + error del campo.
class FilaCampo : public QWidget
{
public:
    FilaCampo(const QString &etiqueta, QWidget *campo, const QString &ayuda = QString(), QWidget *padre = nullptr);
    void setError(const QString &mensaje);
    void limpiarError() { setError(QString()); }
    QWidget *campo() const { return m_campo; }
    void setAyuda(const QString &ayuda);
private:
    QWidget *m_campo;
    QLabel *m_ayuda;
    QLabel *m_error;
};

// Campo enmascarado con botón para mostrar u ocultar la contraseña (RNF-01).
class CampoContrasena : public QLineEdit
{
public:
    explicit CampoContrasena(QWidget *padre = nullptr);
private:
    QAction *m_ver;
};

// − [n] + con validación de rango; solo enteros.
class SelectorCantidad : public QWidget
{
    Q_OBJECT
public:
    explicit SelectorCantidad(QWidget *padre = nullptr);
    int valor() const;
    void setValor(int v);
    void setRango(int minimo, int maximo);
signals:
    void valorCambiado(int valor);
private:
    void actualizarBotones();
    QToolButton *m_menos;
    QToolButton *m_mas;
    QSpinBox *m_numero;
};

// Interruptor de encendido/apagado para disponibilidad rápida.
class Interruptor : public QAbstractButton
{
public:
    explicit Interruptor(QWidget *padre = nullptr);
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    void enterEvent(QEnterEvent *) override;
    void leaveEvent(QEvent *) override;
private:
    bool m_hover = false;
};

// Línea de avance del pedido: Recibido → … → Entregado.
class LineaPasos : public QWidget
{
public:
    explicit LineaPasos(QWidget *padre = nullptr);
    void setPasos(const QStringList &pasos, int actual, bool cancelado = false);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
private:
    QStringList m_pasos;
    int m_actual = 0;
    bool m_cancelado = false;
};

// Tarjeta de indicador numérico para reportes.
class IndicadorMetrica : public Tarjeta
{
public:
    IndicadorMetrica(const QString &titulo, const QString &icono, const char *color, QWidget *padre = nullptr);
    void setValor(const QString &valor, const QString &detalle = QString());
private:
    QLabel *m_valor;
    QLabel *m_detalle;
};
