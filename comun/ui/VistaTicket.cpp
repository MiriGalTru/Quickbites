#include "VistaTicket.h"
#include "Componentes.h"
#include "LogoQuickBites.h"
#include "Tema.h"
#include "Configuracion.h"
#include <QBoxLayout>
#include <QGridLayout>
#include <QLayoutItem>
#include <QScrollArea>

namespace {

void vaciar(QLayout *layout)
{
    while (QLayoutItem *item = layout->takeAt(0)) {
        if (QWidget *w = item->widget()) { w->hide(); w->deleteLater(); }
        if (QLayout *l = item->layout()) { vaciar(l); }
        delete item;
    }
}

QHBoxLayout *filaImporte(const QString &concepto, const QString &importe, QWidget *padre, const QString &estilo = QString())
{
    auto *f = new QHBoxLayout;
    f->addWidget(crearEtiqueta(concepto, estilo.isEmpty() ? QStringLiteral("tenue") : estilo, padre), 1);
    auto *v = crearEtiqueta(importe, estilo.isEmpty() ? QStringLiteral("importe") : estilo, padre);
    v->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    f->addWidget(v);
    return f;
}

}

VistaTicket::VistaTicket(QWidget *padre) : QFrame(padre)
{
    setObjectName("tarjeta");
    m_contenido = new QVBoxLayout(this);
    m_contenido->setContentsMargins(0, 0, 0, 20);
    m_contenido->setSpacing(0);
}

void VistaTicket::mostrar(const PedidoVista &p)
{
    vaciar(m_contenido);

    // Cabecera de marca.
    auto *cabecera = new QFrame(this);
    cabecera->setObjectName("cabeceraTicket");   // el selector por nombre evita pintar también sus etiquetas
    cabecera->setStyleSheet(QStringLiteral("QFrame#cabeceraTicket { border-top-left-radius:14px; border-top-right-radius:14px;"
                                           "background: qlineargradient(x1:0,y1:0,x2:1,y2:0, stop:0 %1, stop:1 %2); }")
                                .arg(Paleta::Rojo, Paleta::Naranja));
    auto *fc = new QHBoxLayout(cabecera);
    fc->setContentsMargins(22, 16, 22, 16);
    fc->setSpacing(12);
    auto *logo = new QLabel(cabecera);
    logo->setFixedSize(50, 50);
    logo->setAlignment(Qt::AlignCenter);
    logo->setPixmap(LogoQuickBites::pixmap(50));   // la placa crema ya viene en el logotipo
    fc->addWidget(logo);
    auto *marca = new QVBoxLayout;
    marca->setSpacing(0);
    marca->addWidget(LogoQuickBites::marcaTexto(14, true, cabecera));
    auto *sub = crearEtiqueta(QStringLiteral("Ticket digital"), QString(), cabecera);
    sub->setStyleSheet(QStringLiteral("color:#FFE9D6; font-size:12px;"));
    marca->addWidget(sub);
    fc->addLayout(marca, 1);
    m_contenido->addWidget(cabecera);

    // Línea punteada de «corte», como en un ticket impreso.
    auto *corte = new QFrame(this);
    corte->setFixedHeight(10);
    corte->setStyleSheet(QStringLiteral("QFrame { border:none; border-bottom:2px dashed %1; margin:0 18px; }").arg(Paleta::BordeFuerte));
    m_contenido->addWidget(corte);

    auto *cuerpo = new QWidget(this);
    auto *c = new QVBoxLayout(cuerpo);
    c->setContentsMargins(22, 18, 22, 0);
    c->setSpacing(12);
    m_contenido->addWidget(cuerpo);

    auto *filaFolio = new QHBoxLayout;
    auto *bloqueFolio = new QVBoxLayout;
    bloqueFolio->setSpacing(2);
    bloqueFolio->addWidget(crearEtiqueta(QStringLiteral("FOLIO"), "eyebrow", cuerpo));
    auto *folio = crearEtiqueta(p.folio, "folioGrande", cuerpo);
    folio->setTextInteractionFlags(Qt::TextSelectableByMouse);
    bloqueFolio->addWidget(folio);
    filaFolio->addLayout(bloqueFolio, 1);
    auto *estado = new InsigniaEstado(cuerpo);
    estado->setEstado(p.estado);
    filaFolio->addWidget(estado, 0, Qt::AlignTop);
    c->addLayout(filaFolio);
    c->addWidget(crearEtiqueta(QLocale(QLocale::Spanish, QLocale::Mexico)
                                   .toString(p.fechaHora, QStringLiteral("dddd d 'de' MMMM yyyy, HH:mm 'h'")),
                               "tenue", cuerpo));

    auto *datos = new QGridLayout;
    datos->setHorizontalSpacing(18);
    datos->setVerticalSpacing(8);
    int fila = 0;
    auto dato = [&](const QString &etiqueta, const QString &valor, int col) {
        auto *bloque = new QVBoxLayout;
        bloque->setSpacing(1);
        bloque->addWidget(crearEtiqueta(etiqueta, "muyTenue", cuerpo));
        auto *v = crearEtiqueta(valor, QString(), cuerpo);
        v->setWordWrap(true);
        v->setStyleSheet(QStringLiteral("font-weight:600;"));
        bloque->addWidget(v);
        datos->addLayout(bloque, fila, col);
    };
    dato(QStringLiteral("Cliente"), p.cliente, 0);
    dato(QStringLiteral("Teléfono"), p.telefonoCliente, 1);
    ++fila;
    dato(QStringLiteral("Modalidad"), textoModalidad(p.modalidad), 0);
    dato(QStringLiteral("Método de pago"), textoMetodo(p.metodoPago), 1);
    ++fila;
    if (p.modalidad == Modalidad::Domicilio) {
        QString dir = p.direccion.enUnaLinea();
        if (!p.direccion.referencias.isEmpty()) dir += QStringLiteral("\nReferencias: ") + p.direccion.referencias;
        auto *bloque = new QVBoxLayout;
        bloque->setSpacing(1);
        bloque->addWidget(crearEtiqueta(QStringLiteral("Dirección de entrega"), "muyTenue", cuerpo));
        auto *v = crearEtiqueta(dir, QString(), cuerpo);
        v->setWordWrap(true);
        v->setStyleSheet(QStringLiteral("font-weight:600;"));
        bloque->addWidget(v);
        datos->addLayout(bloque, fila, 0, 1, 2);
        ++fila;
    }
    if (!p.repartidor.isEmpty()) {
        dato(QStringLiteral("Repartidor"), p.repartidor, 0);
        dato(QStringLiteral("Vehículo"), p.vehiculo, 1);
        ++fila;
    }
    c->addLayout(datos);
    c->addWidget(crearSeparador(cuerpo));

    c->addWidget(crearEtiqueta(QStringLiteral("Detalle del pedido"), "seccion", cuerpo));
    for (const auto &l : p.lineas) {
        auto *bloque = new QVBoxLayout;
        bloque->setSpacing(2);
        auto *f = new QHBoxLayout;
        auto *nombre = crearEtiqueta(QStringLiteral("%1 × %2").arg(l.cantidad).arg(l.platillo), QString(), cuerpo);
        nombre->setStyleSheet(QStringLiteral("font-weight:700;"));
        nombre->setWordWrap(true);
        f->addWidget(nombre, 1);
        auto *imp = crearEtiqueta(Dinero::formato(l.subtotal()), "importe", cuerpo);
        imp->setAlignment(Qt::AlignRight | Qt::AlignTop);
        f->addWidget(imp, 0, Qt::AlignTop);
        bloque->addLayout(f);
        QString detalle = QStringLiteral("%1 c/u").arg(Dinero::formato(l.precioUnitario));
        if (!l.extras.isEmpty()) detalle = QStringLiteral("Extras: %1 · %2").arg(l.textoExtras(), detalle);
        auto *d = crearEtiqueta(detalle, "muyTenue", cuerpo);
        d->setWordWrap(true);
        bloque->addWidget(d);
        if (!l.notas.isEmpty()) {
            auto *n = crearEtiqueta(QStringLiteral("Nota: ") + l.notas, "nota", cuerpo);
            n->setWordWrap(true);
            bloque->addWidget(n);
        }
        c->addLayout(bloque);
    }
    c->addWidget(crearSeparador(cuerpo));
    c->addLayout(filaImporte(QStringLiteral("Subtotal"), Dinero::formato(p.subtotal), cuerpo));
    c->addLayout(filaImporte(p.modalidad == Modalidad::Domicilio ? QStringLiteral("Envío a domicilio")
                                                                 : QStringLiteral("Envío (para llevar)"),
                             Dinero::formato(p.envio), cuerpo));
    auto *total = new QHBoxLayout;
    total->addWidget(crearEtiqueta(QStringLiteral("Total"), "seccion", cuerpo), 1);
    total->addWidget(crearEtiqueta(Dinero::formato(p.total), "importeGrande", cuerpo));
    c->addLayout(total);
    c->addWidget(crearEtiqueta(QStringLiteral("Precios con IVA incluido (%1 %): %2")
                                   .arg(Config::TASA_IVA).arg(Dinero::formato(Dinero::ivaIncluido(p.total, Config::TASA_IVA))),
                               "muyTenue", cuerpo));
    if (p.estado == EstadoPedido::Cancelado) {
        auto *aviso = new AvisoEnLinea(cuerpo);
        aviso->mostrar(AvisoEnLinea::Alerta, p.motivoCancelacion.isEmpty()
                                                 ? QStringLiteral("Este pedido fue cancelado.")
                                                 : QStringLiteral("Pedido cancelado. Motivo: ") + p.motivoCancelacion);
        c->addWidget(aviso);
    }
}

DialogoTicket::DialogoTicket(const PedidoVista &pedido, const QString &titulo, QWidget *padre) : QDialog(padre)
{
    setWindowTitle(titulo + QStringLiteral(" · QuickBites"));
    setWindowIcon(LogoQuickBites::iconoVentana());
    resize(540, 720);
    setMinimumSize(440, 420);
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(18, 18, 18, 16);
    col->setSpacing(12);
    auto *lienzo = new QWidget;
    auto *l = new QVBoxLayout(lienzo);
    l->setContentsMargins(0, 0, 6, 0);
    auto *ticket = new VistaTicket(lienzo);
    ticket->mostrar(pedido);
    l->addWidget(ticket);
    l->addStretch(1);
    col->addWidget(envolverEnScroll(lienzo, this), 1);
    auto *fila = new QHBoxLayout;
    fila->addStretch(1);
    auto *cerrar = crearBoton(QStringLiteral("Cerrar"), TipoBoton::Primario, QString(), this);
    cerrar->setDefault(true);
    connect(cerrar, &QPushButton::clicked, this, &QDialog::accept);
    fila->addWidget(cerrar);
    col->addLayout(fila);
}
