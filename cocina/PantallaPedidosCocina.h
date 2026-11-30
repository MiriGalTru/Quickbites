#pragma once
#include <QWidget>
#include <QSet>
#include <QTimer>
#include <functional>
#include "modelo/Vistas.h"

class QListWidget;
class QButtonGroup;
class QVBoxLayout;
class QLabel;
class QFrame;
class QStackedWidget;
class AvisoEnLinea;

// Gestión de comandas (RF-26 a RF-29): lista por estado del más antiguo al más
// reciente con tiempo transcurrido, detalle completo y acciones según el estado.
// Política de recarga: botón Actualizar y revisión automática cada
// Config::SEGUNDOS_REFRESCO_COCINA segundos para detectar pedidos nuevos.
class PantallaPedidosCocina : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaPedidosCocina(QWidget *padre = nullptr);
    void recargar();
    void activarRevision(bool activa);
    void seleccionarEstado(EstadoPedido estado);
signals:
    void pendientesCambiados(int recibidos);
private:
    void mostrarDetalle();
    void ejecutar(int id, EstadoPedido esperado, const std::function<void(PedidoVista &)> &accion, const QString &exito);
    void aceptar(const PedidoVista &p);
    void cancelar(const PedidoVista &p);
    void marcarListo(const PedidoVista &p);
    void asignar(const PedidoVista &p);
    void marcarEntregado(const PedidoVista &p);

    QButtonGroup *m_filtros;
    QListWidget *m_lista;
    QStackedWidget *m_panel;
    QVBoxLayout *m_detalle;
    QLabel *m_actualizado;
    QFrame *m_bannerNuevo;
    QLabel *m_textoNuevo;
    AvisoEnLinea *m_aviso;
    QTimer m_revision;
    QList<PedidoVista> m_visibles;
    QSet<int> m_conocidos;
    bool m_primeraCarga = true;
    EstadoPedido m_estado = EstadoPedido::Recibido;
};
