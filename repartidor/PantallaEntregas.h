#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class QVBoxLayout;
class QStackedWidget;
class QLabel;
class AvisoEnLinea;

// Pedidos asignados al repartidor en sesión (RF-38 a RF-41): datos del cliente,
// dirección, pago y total; «En camino» al recoger y «Entregado» al terminar,
// con confirmación explícita del cobro cuando el pago es en efectivo.
class PantallaEntregas : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaEntregas(QWidget *padre = nullptr);
    void setRepartidor(const QString &nombre) { m_repartidor = nombre; }
    void recargar();
signals:
    void activosCambiados(int n);
private:
    void recoger(const PedidoVista &p);
    void entregar(const PedidoVista &p);
    QString m_repartidor;
    QStackedWidget *m_estados;
    QVBoxLayout *m_lista;
    QLabel *m_actualizado;
    AvisoEnLinea *m_aviso;
};

// Historial de entregas propias (RF-42).
class PantallaHistorialEntregas : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaHistorialEntregas(QWidget *padre = nullptr);
    void setRepartidor(const QString &nombre) { m_repartidor = nombre; }
    void recargar();
private:
    QString m_repartidor;
    class QTableWidget *m_tabla;
    QStackedWidget *m_estados;
    QLabel *m_resumen;
    QList<PedidoVista> m_pedidos;
};
