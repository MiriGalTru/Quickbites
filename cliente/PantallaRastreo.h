#pragma once
#include <QWidget>

class QVBoxLayout;
class QStackedWidget;
class QLabel;
class AvisoEnLinea;

// Seguimiento de pedidos activos con actualización manual (RF-22).
// Muestra tiempo estimado, repartidor asignado y permite cancelar solo en «Recibido».
class PantallaRastreo : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaRastreo(QWidget *padre = nullptr);
    void recargar();
signals:
    void irAlMenu();
    void pedidosCambiados();
private:
    void cancelarPedido(int id, const QString &folio);
    QStackedWidget *m_estados;
    QVBoxLayout *m_lista;
    QLabel *m_actualizado;
    AvisoEnLinea *m_aviso;
};
