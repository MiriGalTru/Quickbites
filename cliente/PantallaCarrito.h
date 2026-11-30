#pragma once
#include <QWidget>

class Carrito;
class QVBoxLayout;
class QStackedWidget;
class QLabel;
class AvisoEnLinea;
class QPushButton;

// Carrito: líneas con extras y notas, cantidad editable, eliminar o vaciar con
// confirmación y subtotal general recalculado tras cada cambio (RF-11 a RF-14).
class PantallaCarrito : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaCarrito(Carrito *carrito, QWidget *padre = nullptr);
signals:
    void continuarSolicitado();
    void irAlMenu();
private:
    void reconstruir();
    Carrito *m_carrito;
    QStackedWidget *m_estados;
    QVBoxLayout *m_lineas;
    QLabel *m_articulos;
    QLabel *m_subtotal;
    AvisoEnLinea *m_aviso;
    QPushButton *m_vaciar;
    bool m_soloImportes = false;   // cambio de cantidad: no reconstruir la línea en uso
};
