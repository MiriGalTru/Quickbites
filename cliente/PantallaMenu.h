#pragma once
#include <QWidget>
#include <QTimer>
#include "modelo/Vistas.h"

class QLineEdit;
class QGridLayout;
class QHBoxLayout;
class QButtonGroup;
class QStackedWidget;
class EstadoVacio;
class AvisoEnLinea;

// Exploración del catálogo: categorías activas, búsqueda por nombre y tarjetas
// de platillos con precio base. Los agotados se ven pero no se pueden elegir
// (RF-06, RF-07; RF-02 del documento narrativo).
class PantallaMenu : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaMenu(QWidget *padre = nullptr);
    void recargar();
    void mostrarConfirmacion(const QString &texto);
    void mostrarErrorCarga();
signals:
    void platilloElegido(int platilloId);
protected:
    void resizeEvent(QResizeEvent *evento) override;
private:
    void reconstruirCategorias();
    void filtrar();
    void acomodar();
    int columnas() const;

    QLineEdit *m_busqueda;
    QHBoxLayout *m_chips;
    QButtonGroup *m_grupoChips;
    QStackedWidget *m_estados;
    QWidget *m_rejillaContenedor;
    QGridLayout *m_rejilla;
    EstadoVacio *m_vacio;
    AvisoEnLinea *m_aviso;
    QTimer m_ocultarAviso;
    QList<QWidget *> m_tarjetas;
    int m_categoria = 0;
    int m_columnasActuales = 0;
};
