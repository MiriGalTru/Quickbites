#pragma once
#include <QWidget>
#include "modelo/Vistas.h"

class QTableWidget;
class QStackedWidget;

// Historial del cliente: del más reciente al más antiguo, con detalle y ticket (RF-23, RF-24).
class PantallaHistorialCliente : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaHistorialCliente(QWidget *padre = nullptr);
    void recargar();
private:
    void abrir(int fila);
    QTableWidget *m_tabla;
    QStackedWidget *m_estados;
    QList<PedidoVista> m_pedidos;
};
