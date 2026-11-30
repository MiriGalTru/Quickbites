#pragma once
#include <QWidget>

class QDateEdit;
class QComboBox;
class IndicadorMetrica;
class GraficaBarras;
class AvisoEnLinea;

// Reportes de negocio: ingresos, platillos más vendidos, horarios pico y
// tiempos promedio de preparación y entrega en un rango de fechas.
class PantallaReportes : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaReportes(QWidget *padre = nullptr);
    void generar();
private:
    QDateEdit *m_desde;
    QDateEdit *m_hasta;
    QComboBox *m_categoria;
    AvisoEnLinea *m_aviso;
    IndicadorMetrica *m_ingresos, *m_pedidos, *m_ticket, *m_preparacion, *m_entrega, *m_cancelados;
    GraficaBarras *m_ranking;
    GraficaBarras *m_horas;
};
