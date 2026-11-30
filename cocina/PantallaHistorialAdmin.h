#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class QLineEdit;
class QDateEdit;
class QComboBox;
class QTableWidget;
class QStackedWidget;
class QLabel;
class AvisoEnLinea;
class FilaCampo;

// Historial de pedidos con filtros por folio, fechas, estado, cliente y repartidor (RF-30).
class PantallaHistorialAdmin : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaHistorialAdmin(QWidget *padre = nullptr);
    void recargar();
    void limpiarFiltros();
private:
    void buscar();
    QLineEdit *m_folio;
    QDateEdit *m_desde;
    QDateEdit *m_hasta;
    QComboBox *m_estado;
    QLineEdit *m_cliente;
    QComboBox *m_repartidor;
    FilaCampo *m_filaFolio;
    AvisoEnLinea *m_aviso;
    QTableWidget *m_tabla;
    QStackedWidget *m_estados;
    QLabel *m_resumen;
    QList<PedidoVista> m_resultado;
};
