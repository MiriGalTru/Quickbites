#include "PantallaHistorialCliente.h"
#include "ui/Componentes.h"
#include "ui/TablaPedidos.h"
#include "ui/VistaTicket.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QStackedWidget>
#include <QTableWidget>

PantallaHistorialCliente::PantallaHistorialCliente(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(16);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Historial de pedidos"),
                                            QStringLiteral("Todos tus pedidos, del más reciente al más antiguo. Abre uno para ver su detalle y ticket."), this);
    auto *actualizar = crearBotonActualizar(QStringLiteral("Actualizar historial"), this);
    encabezado->acciones()->addWidget(actualizar);
    col->addWidget(encabezado);

    m_estados = new QStackedWidget(this);
    m_tabla = TablaPedidos::crear({TablaPedidos::Folio, TablaPedidos::Fecha, TablaPedidos::Articulos,
                                   TablaPedidos::Modalidad, TablaPedidos::Total, TablaPedidos::Estado, TablaPedidos::Accion}, m_estados);
    m_estados->addWidget(m_tabla);
    m_estados->addWidget(new EstadoVacio(QStringLiteral("historial"), QStringLiteral("Aún no tienes pedidos"),
                                         QStringLiteral("Tus compras aparecerán aquí después de confirmar tu primer pedido."), m_estados));
    col->addWidget(m_estados, 1);

    connect(actualizar, &QToolButton::clicked, this, &PantallaHistorialCliente::recargar);
    connect(m_tabla, &QTableWidget::cellActivated, this, [this](int fila, int) { abrir(fila); });
}

void PantallaHistorialCliente::recargar()
{
    m_pedidos = DatosDemo::instancia().pedidosDelCliente();
    m_estados->setCurrentIndex(m_pedidos.isEmpty() ? 1 : 0);
    TablaPedidos::llenar(m_tabla, m_pedidos, [this](int fila) { abrir(fila); });
}

void PantallaHistorialCliente::abrir(int fila)
{
    if (fila < 0 || fila >= m_pedidos.size()) return;
    DialogoTicket d(m_pedidos[fila], QStringLiteral("Detalle del pedido"), this);
    d.exec();
}
