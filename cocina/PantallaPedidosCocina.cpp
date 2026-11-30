#include "PantallaPedidosCocina.h"
#include "DialogosCocina.h"
#include "ui/Componentes.h"
#include "ui/Dialogos.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "demo/DatosDemo.h"
#include "Configuracion.h"
#include <QApplication>
#include <QBoxLayout>
#include <QButtonGroup>
#include <QListWidget>
#include <QScrollArea>
#include <QSplitter>
#include <QStackedWidget>
#include <algorithm>

namespace {

const QList<EstadoPedido> kEstados = {EstadoPedido::Recibido, EstadoPedido::EnPreparacion, EstadoPedido::Listo, EstadoPedido::EnCamino};

QString transcurrido(const QDateTime &desde)
{
    const qint64 min = desde.secsTo(QDateTime::currentDateTime()) / 60;
    if (min < 1) return QStringLiteral("hace menos de 1 min");
    if (min < 60) return QStringLiteral("hace %1 min").arg(min);
    return QStringLiteral("hace %1 h %2 min").arg(min / 60).arg(min % 60);
}

bool retrasado(const PedidoVista &p)
{
    return p.estado == EstadoPedido::Recibido &&
           p.fechaHora.secsTo(QDateTime::currentDateTime()) > Config::MINUTOS_ALERTA_ACEPTACION * 60;
}

QWidget *filaComanda(const PedidoVista &p)
{
    auto *w = new QWidget;
    w->setAttribute(Qt::WA_TransparentForMouseEvents);
    auto *f = new QHBoxLayout(w);
    f->setContentsMargins(0, 0, 14, 0);
    f->setSpacing(12);
    auto *franja = new QFrame(w);
    franja->setFixedWidth(5);
    franja->setStyleSheet(QStringLiteral("background:%1; border-top-left-radius:11px; border-bottom-left-radius:11px;")
                              .arg(retrasado(p) ? Paleta::Error : (p.modalidad == Modalidad::Domicilio ? Paleta::Naranja : Paleta::Amarillo)));
    f->addWidget(franja);
    auto *col = new QVBoxLayout;
    col->setContentsMargins(0, 10, 0, 10);
    col->setSpacing(3);
    auto *arriba = new QHBoxLayout;
    auto *folio = crearEtiqueta(p.folio, QString(), w);
    folio->setStyleSheet(QStringLiteral("font-weight:800;"));
    arriba->addWidget(folio, 1);
    arriba->addWidget(crearEtiqueta(Dinero::formato(p.total), "importe", w));
    col->addLayout(arriba);
    auto *abajo = new QHBoxLayout;
    abajo->setSpacing(6);
    abajo->addWidget(crearIcono(p.modalidad == Modalidad::Domicilio ? QStringLiteral("casa") : QStringLiteral("bolsa"),
                                Paleta::color(Paleta::Texto2), 14, w));
    abajo->addWidget(crearEtiqueta(QStringLiteral("%1 · %2 · %3 art.")
                                       .arg(p.fechaHora.toString(QStringLiteral("HH:mm")), textoModalidad(p.modalidad))
                                       .arg(p.articulos()), "tenue", w), 1);
    col->addLayout(abajo);
    auto *tiempo = crearEtiqueta(retrasado(p) ? QStringLiteral("Retraso crítico · %1 sin aceptar").arg(transcurrido(p.fechaHora))
                                              : transcurrido(p.fechaHora), "muyTenue", w);
    if (retrasado(p)) tiempo->setStyleSheet(QStringLiteral("color:%1; font-weight:700; font-size:12px;").arg(Paleta::Error));
    col->addWidget(tiempo);
    f->addLayout(col, 1);
    return w;
}

}

PantallaPedidosCocina::PantallaPedidosCocina(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(14);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Comandas"),
                                            QStringLiteral("Pedidos por estado, del más antiguo al más reciente."), this);
    m_actualizado = crearEtiqueta(QString(), "muyTenue", this);
    encabezado->acciones()->addWidget(m_actualizado);
    auto *actualizar = crearBotonActualizar(QStringLiteral("Actualizar comandas (también se revisan cada %1 s)")
                                                .arg(Config::SEGUNDOS_REFRESCO_COCINA), this);
    encabezado->acciones()->addWidget(actualizar);
    col->addWidget(encabezado);

    m_bannerNuevo = new QFrame(this);
    m_bannerNuevo->setObjectName("bannerAlerta");
    auto *fb = new QHBoxLayout(m_bannerNuevo);
    fb->setContentsMargins(14, 10, 10, 10);
    fb->addWidget(crearIcono(QStringLiteral("alerta"), Paleta::color(Paleta::Rojo), 20, m_bannerNuevo));
    m_textoNuevo = crearEtiqueta(QString(), QString(), m_bannerNuevo);
    m_textoNuevo->setStyleSheet(QStringLiteral("color:%1; font-weight:700;").arg(Paleta::RojoOscuro));
    fb->addWidget(m_textoNuevo, 1);
    auto *cerrarBanner = crearBotonIcono(QStringLiteral("cerrar"), QStringLiteral("Ocultar aviso"), m_bannerNuevo);
    fb->addWidget(cerrarBanner);
    m_bannerNuevo->hide();
    col->addWidget(m_bannerNuevo);

    auto *filtros = new QHBoxLayout;
    filtros->setSpacing(8);
    m_filtros = new QButtonGroup(this);
    for (EstadoPedido e : kEstados) {
        auto *chip = new QPushButton(this);
        chip->setObjectName("chip");
        chip->setCheckable(true);
        chip->setCursor(Qt::PointingHandCursor);
        m_filtros->addButton(chip, int(e));
        filtros->addWidget(chip);
    }
    m_filtros->button(int(EstadoPedido::Recibido))->setChecked(true);
    filtros->addStretch(1);
    col->addLayout(filtros);
    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);

    auto *division = new QSplitter(Qt::Horizontal, this);
    division->setChildrenCollapsible(false);
    division->setHandleWidth(16);
    m_lista = new QListWidget(division);
    m_lista->setObjectName("listaComandas");
    m_lista->setMinimumWidth(300);
    m_lista->setAccessibleName(QStringLiteral("Lista de comandas"));
    m_lista->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_lista->setStyleSheet(QStringLiteral(
        "QListWidget#listaComandas { background:transparent; border:none; outline:0; }"
        "QListWidget#listaComandas::item { background:#FFFFFF; border:1px solid %1; border-radius:12px; margin:0 4px 10px 0; }"
        "QListWidget#listaComandas::item:hover { border-color:%2; }"
        "QListWidget#listaComandas::item:selected { background:%3; border:2px solid %4; color:%5; }")
        .arg(Paleta::Borde, Paleta::Naranja, Paleta::RojoSuave, Paleta::Rojo, Paleta::Tinta));
    m_panel = new QStackedWidget(division);
    auto *lienzo = new QWidget;
    m_detalle = new QVBoxLayout(lienzo);
    m_detalle->setContentsMargins(0, 0, 8, 0);
    m_panel->addWidget(envolverEnScroll(lienzo, m_panel));
    m_panel->addWidget(new EstadoVacio(QStringLiteral("pedidos"), QStringLiteral("No hay comandas en este estado"),
                                       QStringLiteral("Cuando lleguen pedidos aparecerán aquí."), m_panel));
    division->addWidget(m_lista);
    division->addWidget(m_panel);
    division->setStretchFactor(0, 2);
    division->setStretchFactor(1, 3);
    division->setSizes({360, 560});
    col->addWidget(division, 1);

    m_revision.setInterval(Config::SEGUNDOS_REFRESCO_COCINA * 1000);
    connect(&m_revision, &QTimer::timeout, this, &PantallaPedidosCocina::recargar);
    connect(actualizar, &QToolButton::clicked, this, [this] { m_aviso->ocultar(); recargar(); });
    connect(cerrarBanner, &QToolButton::clicked, m_bannerNuevo, &QWidget::hide);
    connect(m_filtros, &QButtonGroup::idClicked, this, [this](int id) {
        m_estado = static_cast<EstadoPedido>(id);
        m_aviso->ocultar();
        recargar();
    });
    connect(m_lista, &QListWidget::currentRowChanged, this, &PantallaPedidosCocina::mostrarDetalle);
}

void PantallaPedidosCocina::activarRevision(bool activa)
{
    if (activa) { m_primeraCarga = true; m_conocidos.clear(); recargar(); m_revision.start(); }
    else { m_revision.stop(); m_bannerNuevo->hide(); }
}

void PantallaPedidosCocina::seleccionarEstado(EstadoPedido estado)
{
    m_estado = estado;
    m_filtros->button(int(estado))->setChecked(true);
    recargar();
}

void PantallaPedidosCocina::recargar()
{
    auto &todos = DatosDemo::instancia().pedidos();
    QMap<EstadoPedido, int> conteo;
    QStringList nuevos;
    for (const auto &p : todos) {
        conteo[p.estado]++;
        if (p.estado == EstadoPedido::Recibido && !m_conocidos.contains(p.id)) {
            if (!m_primeraCarga) nuevos << p.folio;
            m_conocidos.insert(p.id);
        }
    }
    m_primeraCarga = false;
    if (!nuevos.isEmpty()) {
        m_textoNuevo->setText(nuevos.size() == 1 ? QStringLiteral("Nuevo pedido recibido: %1").arg(nuevos.first())
                                                 : QStringLiteral("%1 pedidos nuevos: %2").arg(nuevos.size()).arg(nuevos.join(QStringLiteral(", "))));
        m_bannerNuevo->show();
        QApplication::beep();   // alerta sonora de nueva orden
    }
    for (EstadoPedido e : kEstados)
        m_filtros->button(int(e))->setText(QStringLiteral("%1  %2").arg(textoEstado(e)).arg(conteo.value(e)));
    emit pendientesCambiados(conteo.value(EstadoPedido::Recibido));

    const int seleccionado = m_lista->currentRow() >= 0 && m_lista->currentRow() < m_visibles.size()
                                 ? m_visibles[m_lista->currentRow()].id : 0;
    m_visibles.clear();
    for (const auto &p : todos) if (p.estado == m_estado) m_visibles << p;
    std::sort(m_visibles.begin(), m_visibles.end(), [](const PedidoVista &a, const PedidoVista &b) { return a.fechaHora < b.fechaHora; });

    const QSignalBlocker bloqueo(m_lista);
    m_lista->clear();
    int fila = 0;
    for (int i = 0; i < m_visibles.size(); ++i) {
        auto *item = new QListWidgetItem(m_lista);
        item->setSizeHint(QSize(0, 88));
        item->setData(Qt::AccessibleTextRole, QStringLiteral("%1, %2").arg(m_visibles[i].folio, Dinero::formato(m_visibles[i].total)));
        m_lista->setItemWidget(item, filaComanda(m_visibles[i]));
        if (m_visibles[i].id == seleccionado) fila = i;
    }
    m_actualizado->setText(QStringLiteral("Actualizado %1").arg(QTime::currentTime().toString(QStringLiteral("HH:mm:ss"))));
    if (m_visibles.isEmpty()) { m_panel->setCurrentIndex(1); return; }
    m_lista->setCurrentRow(fila);
    mostrarDetalle();
}

void PantallaPedidosCocina::mostrarDetalle()
{
    while (QLayoutItem *item = m_detalle->takeAt(0)) {
        if (item->widget()) { item->widget()->hide(); item->widget()->deleteLater(); }
        delete item;
    }
    const int fila = m_lista->currentRow();
    if (fila < 0 || fila >= m_visibles.size()) { m_panel->setCurrentIndex(1); return; }
    m_panel->setCurrentIndex(0);
    const PedidoVista p = m_visibles[fila];

    auto *t = new Tarjeta(nullptr, 24, 14);
    auto *cab = new QHBoxLayout;
    auto *ident = new QVBoxLayout;
    ident->setSpacing(2);
    ident->addWidget(crearEtiqueta(QStringLiteral("COMANDA"), "eyebrow", t));
    ident->addWidget(crearEtiqueta(p.folio, "folioGrande", t));
    ident->addWidget(crearEtiqueta(QStringLiteral("Recibido a las %1 · %2").arg(p.fechaHora.toString(QStringLiteral("HH:mm")), transcurrido(p.fechaHora)), "tenue", t));
    cab->addLayout(ident, 1);
    auto *estado = new InsigniaEstado(t);
    estado->setEstado(p.estado);
    cab->addWidget(estado, 0, Qt::AlignTop);
    t->contenido()->addLayout(cab);
    if (retrasado(p)) {
        auto *alerta = new AvisoEnLinea(t);
        alerta->mostrar(AvisoEnLinea::Error, QStringLiteral("Retraso crítico: lleva más de %1 minutos sin aceptarse.").arg(Config::MINUTOS_ALERTA_ACEPTACION));
        t->contenido()->addWidget(alerta);
    }
    if (p.tiempoEstimadoMin > 0 && p.estado == EstadoPedido::EnPreparacion) {
        auto *info = new AvisoEnLinea(t);
        info->mostrar(AvisoEnLinea::Info, QStringLiteral("Tiempo estimado: %1 min · listo aprox. a las %2")
                                              .arg(p.tiempoEstimadoMin)
                                              .arg(p.aceptadoEn.addSecs(60LL * p.tiempoEstimadoMin).toString(QStringLiteral("HH:mm"))));
        t->contenido()->addWidget(info);
    }

    // Datos del cliente y la entrega.
    auto *datos = new QFrame(t);
    datos->setObjectName("tarjetaSuave");
    auto *g = new QGridLayout(datos);
    g->setContentsMargins(16, 12, 16, 12);
    g->setHorizontalSpacing(20);
    g->setVerticalSpacing(8);
    auto dato = [&](int r, int c, const QString &etq, const QString &valor) {
        auto *b = new QVBoxLayout;
        b->setSpacing(1);
        b->addWidget(crearEtiqueta(etq, "muyTenue", datos));
        auto *v = crearEtiqueta(valor, QString(), datos);
        v->setWordWrap(true);
        v->setStyleSheet(QStringLiteral("font-weight:600;"));
        v->setTextInteractionFlags(Qt::TextSelectableByMouse);
        b->addWidget(v);
        g->addLayout(b, r, c, Qt::AlignTop);
    };
    dato(0, 0, QStringLiteral("Cliente"), p.cliente);
    dato(0, 1, QStringLiteral("Teléfono"), p.telefonoCliente);
    dato(1, 0, QStringLiteral("Modalidad"), textoModalidad(p.modalidad));
    dato(1, 1, QStringLiteral("Método de pago"), textoMetodo(p.metodoPago));
    if (p.modalidad == Modalidad::Domicilio) {
        dato(2, 0, QStringLiteral("Dirección"), p.direccion.enUnaLinea() +
             (p.direccion.referencias.isEmpty() ? QString() : QStringLiteral("\nRef.: ") + p.direccion.referencias));
        dato(2, 1, QStringLiteral("Repartidor"), p.repartidor.isEmpty() ? QStringLiteral("Sin asignar") : p.repartidor);
    }
    t->contenido()->addWidget(datos);

    t->contenido()->addWidget(crearEtiqueta(QStringLiteral("Platillos"), "seccion", t));
    for (const auto &l : p.lineas) {
        auto *linea = new QHBoxLayout;
        linea->setSpacing(12);
        auto *cantidad = crearEtiqueta(QStringLiteral("%1×").arg(l.cantidad), QString(), t);
        cantidad->setFixedWidth(42);
        cantidad->setAlignment(Qt::AlignCenter);
        cantidad->setStyleSheet(QStringLiteral("background:%1; color:%2; border-radius:8px; font-weight:800; font-size:15px; padding:4px;")
                                    .arg(Paleta::NaranjaSuave, Paleta::RojoOscuro));
        linea->addWidget(cantidad, 0, Qt::AlignTop);
        auto *textos = new QVBoxLayout;
        textos->setSpacing(3);
        auto *nombre = crearEtiqueta(l.platillo, QString(), t);
        nombre->setStyleSheet(QStringLiteral("font-weight:700; font-size:15px;"));
        nombre->setWordWrap(true);
        textos->addWidget(nombre);
        if (!l.extras.isEmpty()) {
            auto *ex = crearEtiqueta(QStringLiteral("+ ") + l.textoExtras(), "tenue", t);
            ex->setWordWrap(true);
            textos->addWidget(ex);
        }
        if (!l.notas.isEmpty()) {
            auto *n = crearEtiqueta(QStringLiteral("Nota: ") + l.notas, "nota", t);
            n->setWordWrap(true);
            textos->addWidget(n);
        }
        linea->addLayout(textos, 1);
        linea->addWidget(crearEtiqueta(Dinero::formato(l.subtotal()), "importe", t), 0, Qt::AlignTop);
        t->contenido()->addLayout(linea);
    }
    t->contenido()->addWidget(crearSeparador(t));
    auto *totales = new QHBoxLayout;
    totales->addWidget(crearEtiqueta(QStringLiteral("Subtotal %1 · Envío %2").arg(Dinero::formato(p.subtotal), Dinero::formato(p.envio)), "tenue", t), 1);
    totales->addWidget(crearEtiqueta(QStringLiteral("Total"), "seccion", t));
    totales->addWidget(crearEtiqueta(Dinero::formato(p.total), "importeGrande", t));
    t->contenido()->addLayout(totales);

    // Acciones permitidas según el estado actual.
    auto *acciones = new QHBoxLayout;
    acciones->setSpacing(10);
    acciones->addStretch(1);
    auto boton = [&](const QString &texto, TipoBoton tipo, const QString &icono, std::function<void()> f) {
        auto *b = crearBoton(texto, tipo, icono, t);
        b->setMinimumHeight(42);
        acciones->addWidget(b);
        connect(b, &QPushButton::clicked, this, f);
    };
    switch (p.estado) {
    case EstadoPedido::Recibido:
        boton(QStringLiteral("Cancelar pedido"), TipoBoton::Peligro, QStringLiteral("cerrar"), [this, p] { cancelar(p); });
        boton(QStringLiteral("Aceptar pedido"), TipoBoton::Primario, QStringLiteral("check"), [this, p] { aceptar(p); });
        break;
    case EstadoPedido::EnPreparacion:
        boton(QStringLiteral("Marcar como listo"), TipoBoton::Primario, QStringLiteral("paquete"), [this, p] { marcarListo(p); });
        break;
    case EstadoPedido::Listo:
        if (p.modalidad == Modalidad::ParaLlevar)
            boton(QStringLiteral("Entregado en mostrador"), TipoBoton::Primario, QStringLiteral("check"), [this, p] { marcarEntregado(p); });
        else if (p.repartidor.isEmpty())
            boton(QStringLiteral("Asignar repartidor"), TipoBoton::Primario, QStringLiteral("moto"), [this, p] { asignar(p); });
        else
            acciones->addWidget(crearEtiqueta(QStringLiteral("Esperando a que %1 recoja el pedido.").arg(p.repartidor), "tenue", t));
        break;
    case EstadoPedido::EnCamino:
        acciones->addWidget(crearEtiqueta(QStringLiteral("En ruta con %1. El repartidor confirmará la entrega.").arg(p.repartidor), "tenue", t));
        break;
    default:
        break;
    }
    t->contenido()->addLayout(acciones);
    m_detalle->addWidget(t);
    m_detalle->addStretch(1);
}

// Actualización condicional: solo procede si el pedido sigue en el estado esperado,
// para que dos personas no sobrescriban el mismo pedido (RNF-09).
void PantallaPedidosCocina::ejecutar(int id, EstadoPedido esperado, const std::function<void(PedidoVista &)> &accion, const QString &exito)
{
    PedidoVista *actual = DatosDemo::instancia().pedido(id);
    if (!actual) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("El pedido ya no existe."));
    } else if (actual->estado == EstadoPedido::Cancelado && esperado == EstadoPedido::Recibido) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Esta orden fue cancelada por el cliente."));
    } else if (actual->estado != esperado) {
        m_aviso->mostrar(AvisoEnLinea::Alerta, QStringLiteral("El pedido cambió a «%1» mientras lo revisabas. La lista se actualizó.")
                                                   .arg(textoEstado(actual->estado)));
    } else {
        accion(*actual);
        m_aviso->mostrar(AvisoEnLinea::Exito, exito);
    }
    recargar();
}

void PantallaPedidosCocina::aceptar(const PedidoVista &p)
{
    DialogoAceptarPedido d(p, this);
    if (d.exec() != QDialog::Accepted) return;
    const int minutos = d.minutos();
    ejecutar(p.id, EstadoPedido::Recibido, [minutos](PedidoVista &x) {
        x.estado = EstadoPedido::EnPreparacion;
        x.tiempoEstimadoMin = minutos;
        x.aceptadoEn = QDateTime::currentDateTime();
    }, QStringLiteral("Pedido %1 aceptado: %2 min de preparación.").arg(p.folio).arg(minutos));
}

void PantallaPedidosCocina::cancelar(const PedidoVista &p)
{
    DialogoCancelarPedido d(p, this);
    if (d.exec() != QDialog::Accepted) return;
    const QString motivo = d.motivo();
    ejecutar(p.id, EstadoPedido::Recibido, [motivo](PedidoVista &x) {
        x.estado = EstadoPedido::Cancelado;
        x.motivoCancelacion = motivo.isEmpty() ? QStringLiteral("Cancelado por QuickBites.") : motivo;
    }, QStringLiteral("Pedido %1 cancelado. El cliente verá el cambio al consultar.").arg(p.folio));
}

void PantallaPedidosCocina::marcarListo(const PedidoVista &p)
{
    ejecutar(p.id, EstadoPedido::EnPreparacion, [](PedidoVista &x) { x.estado = EstadoPedido::Listo; },
             p.modalidad == Modalidad::Domicilio ? QStringLiteral("Pedido %1 listo. Asígnale un repartidor.").arg(p.folio)
                                                 : QStringLiteral("Pedido %1 listo para entregar en mostrador.").arg(p.folio));
    seleccionarEstado(EstadoPedido::Listo);
}

void PantallaPedidosCocina::asignar(const PedidoVista &p)
{
    DialogoAsignarRepartidor d(p, DatosDemo::instancia().repartidoresActivos(), this);
    if (d.exec() != QDialog::Accepted) return;
    const UsuarioVista r = d.repartidor();
    if (r.id == 0) return;
    PedidoVista *actual = DatosDemo::instancia().pedido(p.id);
    if (actual && !actual->repartidor.isEmpty()) {
        m_aviso->mostrar(AvisoEnLinea::Alerta, QStringLiteral("Otro integrante ya asignó a %1 a este pedido.").arg(actual->repartidor));
        recargar();
        return;
    }
    ejecutar(p.id, EstadoPedido::Listo, [r](PedidoVista &x) { x.repartidor = r.nombre; x.vehiculo = r.vehiculo; },
             QStringLiteral("%1 fue asignado al pedido %2.").arg(r.nombre, p.folio));
}

void PantallaPedidosCocina::marcarEntregado(const PedidoVista &p)
{
    if (!Dialogos::confirmar(this, QStringLiteral("¿Marcar como entregado?"),
                             QStringLiteral("Confirma que el cliente recogió el pedido %1 en mostrador%2.")
                                 .arg(p.folio, p.metodoPago == MetodoPago::Efectivo
                                                   ? QStringLiteral(" y pagó %1 en efectivo").arg(Dinero::formato(p.total)) : QString()),
                             QStringLiteral("Marcar entregado")))
        return;
    ejecutar(p.id, EstadoPedido::Listo, [](PedidoVista &x) {
        x.estado = EstadoPedido::Entregado;
        x.entregadoEn = QDateTime::currentDateTime();
    }, QStringLiteral("Pedido %1 entregado.").arg(p.folio));
}
