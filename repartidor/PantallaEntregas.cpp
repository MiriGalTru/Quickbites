#include "PantallaEntregas.h"
#include "ui/Componentes.h"
#include "ui/Dialogos.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "ui/TablaPedidos.h"
#include "ui/VistaTicket.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QCheckBox>
#include <QGridLayout>
#include <QScrollArea>
#include <QStackedWidget>
#include <QTableWidget>

namespace {

QWidget *dato(const QString &icono, const QString &titulo, const QString &valor, QWidget *padre, bool seleccionable = false)
{
    auto *w = new QWidget(padre);
    auto *f = new QHBoxLayout(w);
    f->setContentsMargins(0, 0, 0, 0);
    f->setSpacing(10);
    f->addWidget(crearIcono(icono, Paleta::color(Paleta::Naranja), 20, w), 0, Qt::AlignTop);
    auto *t = new QVBoxLayout;
    t->setSpacing(1);
    t->addWidget(crearEtiqueta(titulo, "muyTenue", w));
    auto *v = crearEtiqueta(valor, QString(), w);
    v->setWordWrap(true);
    v->setStyleSheet(QStringLiteral("font-weight:600;"));
    if (seleccionable) v->setTextInteractionFlags(Qt::TextSelectableByMouse);
    t->addWidget(v);
    f->addLayout(t, 1);
    return w;
}

// Confirmación de entrega; en efectivo exige marcar que se cobró el total (equivale a S/N).
class DialogoEntrega : public DialogoBase
{
public:
    DialogoEntrega(const PedidoVista &p, QWidget *padre)
        : DialogoBase(QStringLiteral("Confirmar entrega"), QStringLiteral("Pedido %1 · %2").arg(p.folio, p.cliente), padre, QStringLiteral("check"))
    {
        setMinimumWidth(460);
        auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
        auto *confirmar = agregarBoton(QStringLiteral("Marcar entregado"), TipoBoton::Primario, QStringLiteral("check"));
        if (p.metodoPago == MetodoPago::Efectivo) {
            auto *monto = new QFrame(this);
            monto->setObjectName("tarjetaSuave");
            auto *m = new QVBoxLayout(monto);
            m->setContentsMargins(18, 14, 18, 14);
            m->addWidget(crearEtiqueta(QStringLiteral("Monto a cobrar en efectivo"), "tenue", monto));
            m->addWidget(crearEtiqueta(Dinero::formato(p.total), "importeGrande", monto));
            cuerpo()->addWidget(monto);
            auto *cobro = new QCheckBox(QStringLiteral("Sí, recibí %1 en efectivo").arg(Dinero::formato(p.total)), this);
            cuerpo()->addWidget(cobro);
            confirmar->setEnabled(false);
            connect(cobro, &QCheckBox::toggled, confirmar, &QPushButton::setEnabled);
        } else {
            auto *t = crearEtiqueta(QStringLiteral("Pago con %1: no hay monto que cobrar. Confirma que entregaste el pedido al cliente.")
                                        .arg(textoMetodo(p.metodoPago).toLower()), QString(), this);
            t->setWordWrap(true);
            cuerpo()->addWidget(t);
        }
        connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
        connect(confirmar, &QPushButton::clicked, this, &QDialog::accept);
    }
};

}

PantallaEntregas::PantallaEntregas(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(16);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Mis entregas"),
                                            QStringLiteral("Pedidos que te asignó cocina, del más antiguo al más reciente."), this);
    m_actualizado = crearEtiqueta(QString(), "muyTenue", this);
    encabezado->acciones()->addWidget(m_actualizado);
    auto *actualizar = crearBotonActualizar(QStringLiteral("Actualizar: consulta si tienes pedidos nuevos asignados"), this);
    encabezado->acciones()->addWidget(actualizar);
    col->addWidget(encabezado);
    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);

    m_estados = new QStackedWidget(this);
    auto *lienzo = new QWidget;
    m_lista = new QVBoxLayout(lienzo);
    m_lista->setContentsMargins(0, 0, 8, 0);
    m_lista->setSpacing(16);
    m_estados->addWidget(envolverEnScroll(lienzo, m_estados));
    m_estados->addWidget(new EstadoVacio(QStringLiteral("moto"), QStringLiteral("No tienes pedidos asignados por ahora"),
                                         QStringLiteral("Cuando cocina te asigne un pedido aparecerá aquí. Pulsa Actualizar para revisar."), m_estados));
    col->addWidget(m_estados, 1);
    connect(actualizar, &QToolButton::clicked, this, [this] { m_aviso->ocultar(); recargar(); });
}

void PantallaEntregas::recargar()
{
    while (QLayoutItem *item = m_lista->takeAt(0)) {
        if (item->widget()) { item->widget()->hide(); item->widget()->deleteLater(); }
        delete item;
    }
    m_actualizado->setText(QStringLiteral("Actualizado %1").arg(QTime::currentTime().toString(QStringLiteral("HH:mm:ss"))));
    const QList<PedidoVista> pedidos = DatosDemo::instancia().pedidosDelRepartidor(m_repartidor, true);
    emit activosCambiados(pedidos.size());
    if (pedidos.isEmpty()) { m_estados->setCurrentIndex(1); return; }
    m_estados->setCurrentIndex(0);

    for (const PedidoVista &p : pedidos) {
        auto *t = new Tarjeta(nullptr, 22, 14);
        auto *cab = new QHBoxLayout;
        auto *ident = new QVBoxLayout;
        ident->setSpacing(2);
        ident->addWidget(crearEtiqueta(p.estado == EstadoPedido::Listo ? QStringLiteral("LISTO PARA RECOGER") : QStringLiteral("EN RUTA"), "eyebrow", t));
        ident->addWidget(crearEtiqueta(p.folio, "folioGrande", t));
        ident->addWidget(crearEtiqueta(QStringLiteral("Pedido de las %1 · %2 artículo(s)").arg(p.fechaHora.toString(QStringLiteral("HH:mm"))).arg(p.articulos()), "tenue", t));
        cab->addLayout(ident, 1);
        auto *estado = new InsigniaEstado(t);
        estado->setEstado(p.estado);
        cab->addWidget(estado, 0, Qt::AlignTop);
        t->contenido()->addLayout(cab);

        auto *g = new QGridLayout;
        g->setHorizontalSpacing(24);
        g->setVerticalSpacing(12);
        g->addWidget(dato(QStringLiteral("perfil"), QStringLiteral("Cliente"), p.cliente, t), 0, 0);
        g->addWidget(dato(QStringLiteral("telefono"), QStringLiteral("Teléfono"), p.telefonoCliente, t, true), 0, 1);
        QString direccion = p.direccion.enUnaLinea();
        if (!p.direccion.referencias.isEmpty()) direccion += QStringLiteral("\nReferencias: ") + p.direccion.referencias;
        g->addWidget(dato(QStringLiteral("ubicacion"), QStringLiteral("Dirección de entrega"), direccion, t, true), 1, 0, 1, 2);
        g->addWidget(dato(iconoMetodo(p.metodoPago), QStringLiteral("Método de pago"), textoMetodo(p.metodoPago), t), 2, 0);
        g->addWidget(dato(QStringLiteral("pedidos"), QStringLiteral("Total del pedido"), Dinero::formato(p.total), t), 2, 1);
        g->setColumnStretch(0, 1);
        g->setColumnStretch(1, 1);
        t->contenido()->addLayout(g);
        if (p.metodoPago == MetodoPago::Efectivo) {
            auto *cobro = new AvisoEnLinea(t);
            cobro->mostrar(AvisoEnLinea::Alerta, QStringLiteral("Cobrar %1 en efectivo al entregar.").arg(Dinero::formato(p.total)));
            t->contenido()->addWidget(cobro);
        }

        auto *acciones = new QHBoxLayout;
        acciones->setSpacing(10);
        auto *detalle = crearBoton(QStringLiteral("Ver contenido"), TipoBoton::Secundario, QStringLiteral("pedidos"), t);
        acciones->addWidget(detalle);
        acciones->addStretch(1);
        connect(detalle, &QPushButton::clicked, this, [this, p] {
            DialogoTicket d(p, QStringLiteral("Contenido del pedido"), this);
            d.exec();
        });
        if (p.estado == EstadoPedido::Listo) {
            auto *recogerB = crearBoton(QStringLiteral("Recogí el pedido · En camino"), TipoBoton::Primario, QStringLiteral("moto"), t);
            recogerB->setMinimumHeight(44);
            acciones->addWidget(recogerB);
            connect(recogerB, &QPushButton::clicked, this, [this, p] { recoger(p); });
        } else if (p.estado == EstadoPedido::EnCamino) {
            auto *entregarB = crearBoton(QStringLiteral("Marcar como entregado"), TipoBoton::Primario, QStringLiteral("check"), t);
            entregarB->setMinimumHeight(44);
            acciones->addWidget(entregarB);
            connect(entregarB, &QPushButton::clicked, this, [this, p] { entregar(p); });
        }
        t->contenido()->addLayout(acciones);
        m_lista->addWidget(t);
    }
    m_lista->addStretch(1);
}

void PantallaEntregas::recoger(const PedidoVista &p)
{
    PedidoVista *actual = DatosDemo::instancia().pedido(p.id);
    // Solo si es suyo, a domicilio y sigue en «Listo».
    if (!actual || actual->repartidor != m_repartidor || actual->modalidad != Modalidad::Domicilio || actual->estado != EstadoPedido::Listo) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("El pedido ya no está listo para recoger o no está asignado a ti."));
    } else {
        actual->estado = EstadoPedido::EnCamino;
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Pedido %1 en camino. ¡Buen viaje!").arg(p.folio));
    }
    recargar();
}

void PantallaEntregas::entregar(const PedidoVista &p)
{
    DialogoEntrega d(p, this);
    if (d.exec() != QDialog::Accepted) return;
    PedidoVista *actual = DatosDemo::instancia().pedido(p.id);
    if (!actual || actual->repartidor != m_repartidor || actual->estado != EstadoPedido::EnCamino) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Solo puedes marcar como entregado un pedido tuyo que esté «En camino»."));
    } else {
        actual->estado = EstadoPedido::Entregado;
        actual->entregadoEn = QDateTime::currentDateTime();
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Pedido %1 entregado.").arg(p.folio));
    }
    recargar();
}

// ------------------------------------------------------- Historial de entregas
PantallaHistorialEntregas::PantallaHistorialEntregas(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(16);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Historial de entregas"),
                                            QStringLiteral("Tus pedidos cerrados, del más reciente al más antiguo."), this);
    auto *actualizar = crearBotonActualizar(QStringLiteral("Actualizar historial"), this);
    encabezado->acciones()->addWidget(actualizar);
    col->addWidget(encabezado);
    m_estados = new QStackedWidget(this);
    m_tabla = TablaPedidos::crear({TablaPedidos::Folio, TablaPedidos::Fecha, TablaPedidos::Cliente, TablaPedidos::Pago,
                                   TablaPedidos::Total, TablaPedidos::Estado, TablaPedidos::Accion}, m_estados);
    m_estados->addWidget(m_tabla);
    m_estados->addWidget(new EstadoVacio(QStringLiteral("historial"), QStringLiteral("Aún no tienes entregas registradas"),
                                         QString(), m_estados));
    col->addWidget(m_estados, 1);
    m_resumen = crearEtiqueta(QString(), "tenue", this);
    col->addWidget(m_resumen);
    connect(actualizar, &QToolButton::clicked, this, &PantallaHistorialEntregas::recargar);
    connect(m_tabla, &QTableWidget::cellActivated, this, [this](int fila, int) {
        if (fila >= 0 && fila < m_pedidos.size()) { DialogoTicket d(m_pedidos[fila], QStringLiteral("Detalle de la entrega"), this); d.exec(); }
    });
}

void PantallaHistorialEntregas::recargar()
{
    m_pedidos = DatosDemo::instancia().pedidosDelRepartidor(m_repartidor, false);
    m_estados->setCurrentIndex(m_pedidos.isEmpty() ? 1 : 0);
    TablaPedidos::llenar(m_tabla, m_pedidos, [this](int fila) {
        DialogoTicket d(m_pedidos[fila], QStringLiteral("Detalle de la entrega"), this);
        d.exec();
    });
    int entregados = 0;
    for (const auto &p : m_pedidos) if (p.estado == EstadoPedido::Entregado) ++entregados;
    m_resumen->setText(m_pedidos.isEmpty() ? QString() : QStringLiteral("%1 entrega(s) completadas").arg(entregados));
}
