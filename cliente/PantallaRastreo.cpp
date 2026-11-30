#include "PantallaRastreo.h"
#include "ui/Componentes.h"
#include "ui/Dialogos.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "ui/VistaTicket.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QScrollArea>
#include <QStackedWidget>

namespace {

QWidget *bloqueDato(const QString &icono, const QString &titulo, const QString &valor, const QString &detalle, QWidget *padre)
{
    auto *w = new QWidget(padre);
    auto *f = new QHBoxLayout(w);
    f->setContentsMargins(0, 0, 0, 0);
    f->setSpacing(10);
    auto *ic = new QLabel(w);
    ic->setFixedSize(36, 36);
    ic->setAlignment(Qt::AlignCenter);
    ic->setStyleSheet(QStringLiteral("background:%1; border-radius:10px;").arg(Paleta::Superficie2));
    ic->setPixmap(Iconos::pixmap(icono, Paleta::color(Paleta::Naranja), 18));
    f->addWidget(ic, 0, Qt::AlignTop);
    auto *t = new QVBoxLayout;
    t->setSpacing(1);
    t->addWidget(crearEtiqueta(titulo, "muyTenue", w));
    auto *v = crearEtiqueta(valor, QString(), w);
    v->setStyleSheet(QStringLiteral("font-weight:700;"));
    v->setWordWrap(true);
    t->addWidget(v);
    if (!detalle.isEmpty()) {
        auto *d = crearEtiqueta(detalle, "tenue", w);
        d->setWordWrap(true);
        t->addWidget(d);
    }
    f->addLayout(t, 1);
    return w;
}

int indicePaso(const PedidoVista &p)
{
    switch (p.estado) {
    case EstadoPedido::Recibido: return 0;
    case EstadoPedido::EnPreparacion: return 1;
    case EstadoPedido::Listo: return 2;
    case EstadoPedido::EnCamino: return 3;
    case EstadoPedido::Entregado: return p.modalidad == Modalidad::Domicilio ? 4 : 3;
    case EstadoPedido::Cancelado: return 0;
    }
    return 0;
}

}

PantallaRastreo::PantallaRastreo(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(16);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Rastrear pedido"),
                                            QStringLiteral("Estado de tus pedidos activos. Pulsa Actualizar para consultar los cambios más recientes."), this);
    m_actualizado = crearEtiqueta(QString(), "muyTenue", this);
    encabezado->acciones()->addWidget(m_actualizado);
    auto *actualizar = crearBotonActualizar(QStringLiteral("Actualizar: consulta de nuevo el estado de tus pedidos"), this);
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
    auto *vacio = new EstadoVacio(QStringLiteral("rastreo"), QStringLiteral("No tienes pedidos activos"),
                                  QStringLiteral("Cuando hagas un pedido podrás seguir aquí cada etapa hasta la entrega."), m_estados);
    auto *menu = vacio->agregarAccion(QStringLiteral("Ir al menú"));
    m_estados->addWidget(vacio);
    col->addWidget(m_estados, 1);

    connect(actualizar, &QToolButton::clicked, this, [this] { m_aviso->ocultar(); recargar(); });
    connect(menu, &QPushButton::clicked, this, &PantallaRastreo::irAlMenu);
}

void PantallaRastreo::recargar()
{
    while (QLayoutItem *item = m_lista->takeAt(0)) {
        if (item->widget()) { item->widget()->hide(); item->widget()->deleteLater(); }
        delete item;
    }
    m_actualizado->setText(QStringLiteral("Actualizado a las %1").arg(QTime::currentTime().toString(QStringLiteral("HH:mm:ss"))));
    QList<PedidoVista> activos;
    for (const auto &p : DatosDemo::instancia().pedidosDelCliente()) if (estadoActivo(p.estado)) activos << p;
    if (activos.isEmpty()) { m_estados->setCurrentIndex(1); return; }
    m_estados->setCurrentIndex(0);
    const QLocale es(QLocale::Spanish, QLocale::Mexico);

    for (const PedidoVista &p : activos) {
        auto *t = new Tarjeta(nullptr, 22, 16);
        auto *cab = new QHBoxLayout;
        auto *ident = new QVBoxLayout;
        ident->setSpacing(2);
        ident->addWidget(crearEtiqueta(QStringLiteral("PEDIDO"), "eyebrow", t));
        auto *folio = crearEtiqueta(p.folio, "folioGrande", t);
        folio->setTextInteractionFlags(Qt::TextSelectableByMouse);
        ident->addWidget(folio);
        ident->addWidget(crearEtiqueta(es.toString(p.fechaHora, QStringLiteral("d MMM yyyy · HH:mm 'h'")) +
                                           QStringLiteral(" · %1 artículo(s) · %2").arg(p.articulos()).arg(textoModalidad(p.modalidad)),
                                       "tenue", t));
        cab->addLayout(ident, 1);
        auto *estado = new InsigniaEstado(t);
        estado->setEstado(p.estado);
        cab->addWidget(estado, 0, Qt::AlignTop);
        t->contenido()->addLayout(cab);

        auto *pasos = new LineaPasos(t);
        const QStringList etapas = p.modalidad == Modalidad::Domicilio
            ? QStringList{QStringLiteral("Recibido"), QStringLiteral("En preparación"), QStringLiteral("Listo"), QStringLiteral("En camino"), QStringLiteral("Entregado")}
            : QStringList{QStringLiteral("Recibido"), QStringLiteral("En preparación"), QStringLiteral("Listo para recoger"), QStringLiteral("Entregado")};
        pasos->setPasos(etapas, indicePaso(p));
        t->contenido()->addWidget(pasos);

        auto *datos = new QHBoxLayout;
        datos->setSpacing(18);
        QString tiempo, tiempoDetalle;
        if (p.estado == EstadoPedido::Recibido) {
            tiempo = QStringLiteral("Esperando confirmación");
            tiempoDetalle = QStringLiteral("Cocina asignará el tiempo de preparación al aceptar tu pedido.");
        } else if (p.estado == EstadoPedido::EnPreparacion) {
            tiempo = QStringLiteral("%1 min de preparación").arg(p.tiempoEstimadoMin);
            tiempoDetalle = QStringLiteral("Listo aprox. a las %1").arg(p.aceptadoEn.addSecs(60LL * p.tiempoEstimadoMin).toString(QStringLiteral("HH:mm")));
        } else {
            tiempo = QStringLiteral("Preparación terminada");
            tiempoDetalle = p.modalidad == Modalidad::ParaLlevar ? QStringLiteral("Ya puedes recogerlo en mostrador.") : QString();
        }
        datos->addWidget(bloqueDato(QStringLiteral("reloj"), QStringLiteral("Tiempo estimado"), tiempo, tiempoDetalle, t), 1);
        if (p.modalidad == Modalidad::Domicilio) {
            if (p.repartidor.isEmpty())
                datos->addWidget(bloqueDato(QStringLiteral("moto"), QStringLiteral("Repartidor"), QStringLiteral("Por asignar"),
                                            QStringLiteral("Se asigna cuando tu pedido esté listo."), t), 1);
            else
                datos->addWidget(bloqueDato(QStringLiteral("moto"), QStringLiteral("Repartidor"), p.repartidor, p.vehiculo, t), 1);
        } else {
            datos->addWidget(bloqueDato(QStringLiteral("bolsa"), QStringLiteral("Entrega"), QStringLiteral("En mostrador"),
                                        QStringLiteral("Presenta tu folio."), t), 1);
        }
        datos->addWidget(bloqueDato(iconoMetodo(p.metodoPago), QStringLiteral("Pago"), Dinero::formato(p.total), textoMetodo(p.metodoPago), t), 1);
        t->contenido()->addLayout(datos);

        auto *acciones = new QHBoxLayout;
        acciones->addStretch(1);
        if (p.estado == EstadoPedido::Recibido) {
            auto *cancelar = crearBoton(QStringLiteral("Cancelar pedido"), TipoBoton::Peligro, QStringLiteral("cerrar"), t);
            acciones->addWidget(cancelar);
            const int id = p.id;
            const QString f = p.folio;
            connect(cancelar, &QPushButton::clicked, this, [this, id, f] { cancelarPedido(id, f); });
        }
        auto *ticket = crearBoton(QStringLiteral("Ver ticket"), TipoBoton::Secundario, QStringLiteral("pedidos"), t);
        acciones->addWidget(ticket);
        const PedidoVista copia = p;
        connect(ticket, &QPushButton::clicked, this, [this, copia] {
            DialogoTicket d(copia, QStringLiteral("Ticket del pedido"), this);
            d.exec();
        });
        t->contenido()->addLayout(acciones);
        m_lista->addWidget(t);
    }
    m_lista->addStretch(1);
}

void PantallaRastreo::cancelarPedido(int id, const QString &folio)
{
    if (!Dialogos::confirmar(this, QStringLiteral("¿Cancelar el pedido %1?").arg(folio),
                             QStringLiteral("Solo puedes cancelar mientras cocina no haya comenzado a prepararlo. "
                                            "Esta acción no se puede deshacer."),
                             QStringLiteral("Cancelar pedido"), true))
        return;
    // Se vuelve a leer el estado actual: cocina pudo aceptarlo mientras se confirmaba.
    PedidoVista *p = DatosDemo::instancia().pedido(id);
    if (!p) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("El pedido ya no está disponible."));
    } else if (p->estado != EstadoPedido::Recibido) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("El pedido ya está en proceso y no puede ser cancelado."));
    } else {
        p->estado = EstadoPedido::Cancelado;
        p->motivoCancelacion = QStringLiteral("Cancelado por el cliente antes de la preparación.");
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("El pedido %1 fue cancelado.").arg(folio));
        emit pedidosCambiados();
    }
    recargar();
}
