#include "PantallaCheckout.h"
#include "modelo/Carrito.h"
#include "ui/CamposCuenta.h"
#include "ui/Componentes.h"
#include "ui/Dialogos.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "demo/DatosDemo.h"
#include "Configuracion.h"
#include <QBoxLayout>
#include <QButtonGroup>
#include <QRadioButton>
#include <QScrollArea>

namespace {

QPushButton *opcion(const QString &icono, const QString &titulo, const QString &detalle, QWidget *padre)
{
    auto *b = new QPushButton(padre);
    b->setObjectName("opcionTarjeta");
    b->setCheckable(true);
    b->setCursor(Qt::PointingHandCursor);
    b->setMinimumHeight(66);
    b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    b->setAccessibleName(titulo);
    b->setAccessibleDescription(detalle);
    auto *f = new QHBoxLayout(b);
    f->setContentsMargins(16, 10, 16, 10);
    f->setSpacing(12);
    auto *ic = new QLabel(b);
    ic->setFixedSize(40, 40);
    ic->setAlignment(Qt::AlignCenter);
    ic->setStyleSheet(QStringLiteral("background:%1; border-radius:10px;").arg(Paleta::NaranjaSuave));
    ic->setPixmap(Iconos::pixmap(icono, Paleta::color(Paleta::Rojo), 22));
    ic->setAttribute(Qt::WA_TransparentForMouseEvents);
    f->addWidget(ic);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(1);
    auto *t = crearEtiqueta(titulo, QString(), b);
    t->setStyleSheet(QStringLiteral("font-weight:700;"));
    auto *d = crearEtiqueta(detalle, "muyTenue", b);
    d->setWordWrap(true);
    t->setAttribute(Qt::WA_TransparentForMouseEvents);
    d->setAttribute(Qt::WA_TransparentForMouseEvents);
    textos->addWidget(t);
    textos->addWidget(d);
    f->addLayout(textos, 1);
    return b;
}

Tarjeta *seccion(const QString &numero, const QString &titulo, QWidget *padre)
{
    auto *t = new Tarjeta(padre, 22, 14);
    auto *cab = new QHBoxLayout;
    cab->setSpacing(10);
    auto *n = crearEtiqueta(numero, QString(), t);
    n->setFixedSize(26, 26);
    n->setAlignment(Qt::AlignCenter);
    n->setStyleSheet(QStringLiteral("background:%1; color:#FFFFFF; border-radius:13px; font-weight:800;").arg(Paleta::Rojo));
    cab->addWidget(n);
    cab->addWidget(crearEtiqueta(titulo, "seccion", t), 1);
    t->contenido()->addLayout(cab);
    return t;
}

}

PantallaCheckout::PantallaCheckout(Carrito *carrito, QWidget *padre) : QWidget(padre), m_carrito(carrito)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(18);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Confirmar pedido"),
                                            QStringLiteral("Elige cómo quieres recibirlo y cómo vas a pagar."), this);
    auto *volver = crearBoton(QStringLiteral("Regresar al carrito"), TipoBoton::Fantasma, QStringLiteral("regresar"), this);
    encabezado->acciones()->addWidget(volver);
    col->addWidget(encabezado);

    auto *fila = new QHBoxLayout;
    fila->setSpacing(20);
    auto *lienzo = new QWidget;
    auto *pasos = new QVBoxLayout(lienzo);
    pasos->setContentsMargins(0, 0, 8, 0);
    pasos->setSpacing(16);

    // 1. Modalidad
    auto *s1 = seccion(QStringLiteral("1"), QStringLiteral("¿Cómo quieres recibirlo?"), lienzo);
    auto *opciones1 = new QVBoxLayout;
    opciones1->setSpacing(10);
    m_modalidad = new QButtonGroup(this);
    auto *domicilio = opcion(QStringLiteral("casa"), QStringLiteral("A domicilio"),
                             QStringLiteral("Envío de %1").arg(Dinero::formato(Config::COSTO_ENVIO_CENTAVOS)), s1);
    auto *llevar = opcion(QStringLiteral("bolsa"), QStringLiteral("Para llevar"),
                          QStringLiteral("Recoges en mostrador · sin costo de envío"), s1);
    m_modalidad->addButton(domicilio, int(Modalidad::Domicilio));
    m_modalidad->addButton(llevar, int(Modalidad::ParaLlevar));
    opciones1->addWidget(domicilio);
    opciones1->addWidget(llevar);
    s1->contenido()->addLayout(opciones1);
    pasos->addWidget(s1);

    // 2. Dirección
    auto *s2 = seccion(QStringLiteral("2"), QStringLiteral("Dirección de entrega"), lienzo);
    m_notaParaLlevar = crearEtiqueta(QStringLiteral("Recoge tu pedido en el mostrador de QuickBites presentando tu folio."), "tenue", s2);
    m_notaParaLlevar->setWordWrap(true);
    s2->contenido()->addWidget(m_notaParaLlevar);
    m_seccionDireccion = new QWidget(s2);
    auto *dir = new QVBoxLayout(m_seccionDireccion);
    dir->setContentsMargins(0, 0, 0, 0);
    dir->setSpacing(10);
    m_usarRegistrada = new QRadioButton(QStringLiteral("Usar mi dirección registrada"), m_seccionDireccion);
    m_direccionRegistrada = crearEtiqueta(QString(), "tenue", m_seccionDireccion);
    m_direccionRegistrada->setWordWrap(true);
    m_direccionRegistrada->setContentsMargins(28, 0, 0, 0);
    m_usarOtra = new QRadioButton(QStringLiteral("Usar otra dirección solo para este pedido"), m_seccionDireccion);
    m_otraDireccion = new CamposDireccion(m_seccionDireccion);
    m_otraDireccion->setContentsMargins(28, 0, 0, 0);
    dir->addWidget(m_usarRegistrada);
    dir->addWidget(m_direccionRegistrada);
    dir->addWidget(m_usarOtra);
    dir->addWidget(m_otraDireccion);
    s2->contenido()->addWidget(m_seccionDireccion);
    pasos->addWidget(s2);

    // 3. Pago
    auto *s3 = seccion(QStringLiteral("3"), QStringLiteral("Método de pago"), lienzo);
    auto *opciones3 = new QVBoxLayout;
    opciones3->setSpacing(10);
    m_pago = new QButtonGroup(this);
    const QList<MetodoPago> metodos = {MetodoPago::Efectivo, MetodoPago::Tarjeta, MetodoPago::Transferencia};
    const QStringList detalles = {QStringLiteral("Pagas al recibir tu pedido"), QStringLiteral("Débito o crédito"),
                                  QStringLiteral("Transferencia bancaria")};
    for (int i = 0; i < metodos.size(); ++i) {
        auto *b = opcion(iconoMetodo(metodos[i]), textoMetodo(metodos[i]), detalles[i], s3);
        m_pago->addButton(b, int(metodos[i]));
        opciones3->addWidget(b);
    }
    s3->contenido()->addLayout(opciones3);
    auto *seguridad = crearEtiqueta(QStringLiteral("QuickBites no solicita datos bancarios dentro de la aplicación."), "muyTenue", s3);
    s3->contenido()->addWidget(seguridad);
    pasos->addWidget(s3);
    pasos->addStretch(1);
    fila->addWidget(envolverEnScroll(lienzo, this), 1);

    // Resumen previo
    auto *resumen = new Tarjeta(this, 22, 10);
    resumen->setFixedWidth(350);
    auto *r = resumen->contenido();
    r->addWidget(crearEtiqueta(QStringLiteral("Resumen del pedido"), "seccion", resumen));
    m_productos = new QVBoxLayout;
    m_productos->setSpacing(6);
    r->addLayout(m_productos);
    r->addWidget(crearSeparador(resumen));
    auto importe = [&](const QString &t, QLabel *&v) {
        auto *f = new QHBoxLayout;
        f->addWidget(crearEtiqueta(t, "tenue", resumen), 1);
        v = crearEtiqueta(QString(), "importe", resumen);
        f->addWidget(v);
        r->addLayout(f);
    };
    importe(QStringLiteral("Subtotal"), m_subtotal);
    importe(QStringLiteral("Envío"), m_envio);
    auto *ft = new QHBoxLayout;
    ft->addWidget(crearEtiqueta(QStringLiteral("Total"), "seccion", resumen), 1);
    m_total = crearEtiqueta(QString(), "importeGrande", resumen);
    ft->addWidget(m_total);
    r->addLayout(ft);
    m_iva = crearEtiqueta(QString(), "muyTenue", resumen);
    r->addWidget(m_iva);
    m_aviso = new AvisoEnLinea(resumen);
    r->addWidget(m_aviso);
    m_confirmar = crearBoton(QStringLiteral("Confirmar pedido"), TipoBoton::Primario, QStringLiteral("check"), resumen);
    m_confirmar->setMinimumHeight(46);
    auto *cancelar = crearBoton(QStringLiteral("Cancelar compra"), TipoBoton::Fantasma, QString(), resumen);
    r->addWidget(m_confirmar);
    r->addWidget(cancelar);
    r->addStretch(1);
    fila->addWidget(resumen, 0, Qt::AlignTop);
    col->addLayout(fila, 1);

    connect(volver, &QPushButton::clicked, this, &PantallaCheckout::regresar);
    connect(cancelar, &QPushButton::clicked, this, [this] {
        if (Dialogos::confirmar(this, QStringLiteral("¿Cancelar la compra?"),
                                QStringLiteral("No se registrará ningún pedido. Tus productos seguirán en el carrito."),
                                QStringLiteral("Cancelar compra")))
            emit compraCancelada();
    });
    connect(m_modalidad, &QButtonGroup::idClicked, this, [this] { m_aviso->ocultar(); actualizarModalidad(); });
    connect(m_pago, &QButtonGroup::idClicked, this, [this] { m_aviso->ocultar(); });
    connect(m_usarRegistrada, &QRadioButton::toggled, this, [this] { m_otraDireccion->setEnabled(m_usarOtra->isChecked()); });
    connect(m_confirmar, &QPushButton::clicked, this, &PantallaCheckout::confirmar);
}

void PantallaCheckout::setCliente(const UsuarioVista &cliente)
{
    m_cliente = cliente;
}

Modalidad PantallaCheckout::modalidad() const
{
    return static_cast<Modalidad>(m_modalidad->checkedId());
}

void PantallaCheckout::preparar()
{
    m_procesando = false;
    m_confirmar->setEnabled(true);
    m_confirmar->setText(QStringLiteral("Confirmar pedido"));
    m_aviso->ocultar();
    m_modalidad->button(int(Modalidad::Domicilio))->setChecked(true);
    // El método de pago debe elegirse de forma explícita en cada pedido.
    m_pago->setExclusive(false);
    for (QAbstractButton *b : m_pago->buttons()) b->setChecked(false);
    m_pago->setExclusive(true);
    const bool tieneDireccion = !m_cliente.direccion.vacia();
    m_direccionRegistrada->setText(tieneDireccion ? m_cliente.direccion.enUnaLinea() +
                                                        (m_cliente.direccion.referencias.isEmpty() ? QString()
                                                                                                   : QStringLiteral("\nReferencias: ") + m_cliente.direccion.referencias)
                                                  : QStringLiteral("No tienes una dirección registrada."));
    m_usarRegistrada->setEnabled(tieneDireccion);
    (tieneDireccion ? m_usarRegistrada : m_usarOtra)->setChecked(true);
    m_otraDireccion->setDireccion(Direccion());
    m_otraDireccion->setEnabled(!tieneDireccion);
    actualizarModalidad();
}

void PantallaCheckout::actualizarModalidad()
{
    const bool domicilio = modalidad() == Modalidad::Domicilio;
    m_seccionDireccion->setVisible(domicilio);
    m_notaParaLlevar->setVisible(!domicilio);
    actualizarResumen();
}

void PantallaCheckout::actualizarResumen()
{
    while (QLayoutItem *item = m_productos->takeAt(0)) {
        if (QLayout *l = item->layout()) {
            while (QLayoutItem *i = l->takeAt(0)) { if (i->widget()) { i->widget()->hide(); i->widget()->deleteLater(); } delete i; }
        }
        if (item->widget()) { item->widget()->hide(); item->widget()->deleteLater(); }
        delete item;
    }
    for (const auto &l : m_carrito->lineas()) {
        auto *f = new QHBoxLayout;
        auto *t = crearEtiqueta(QStringLiteral("%1 × %2").arg(l.cantidad).arg(l.platillo), QString(), this);
        t->setWordWrap(true);
        if (!l.extras.isEmpty()) t->setToolTip(QStringLiteral("Extras: ") + l.textoExtras());
        f->addWidget(t, 1);
        f->addWidget(crearEtiqueta(Dinero::formato(l.subtotal()), "importe", this), 0, Qt::AlignTop);
        m_productos->addLayout(f);
    }
    // Los importes se recalculan aquí; el servicio volverá a calcularlos al registrar.
    const Centavos subtotal = m_carrito->subtotal();
    const Centavos envio = modalidad() == Modalidad::Domicilio ? Config::COSTO_ENVIO_CENTAVOS : 0;
    m_subtotal->setText(Dinero::formato(subtotal));
    m_envio->setText(envio ? Dinero::formato(envio) : QStringLiteral("Sin costo"));
    m_total->setText(Dinero::formato(subtotal + envio));
    m_iva->setText(QStringLiteral("IVA incluido (%1 %): %2").arg(Config::TASA_IVA)
                       .arg(Dinero::formato(Dinero::ivaIncluido(subtotal + envio, Config::TASA_IVA))));
}

bool PantallaCheckout::revalidarDisponibilidad()
{
    // Vista previa: se consulta el catálogo de ejemplo; después, la BD (RF-18).
    QStringList problemas;
    QList<int> indices;
    const auto &lineas = m_carrito->lineas();
    for (int i = 0; i < lineas.size(); ++i) {
        const PlatilloVista *p = DatosDemo::instancia().platillo(lineas[i].platilloId);
        QString motivo;
        if (!p || !p->disponible) motivo = QStringLiteral("el platillo está agotado");
        for (const auto &e : lineas[i].extras) {
            const ExtraVista *x = DatosDemo::instancia().extra(e.id);
            if (!x || !x->disponible) motivo = QStringLiteral("el extra «%1» está agotado").arg(e.nombre);
        }
        if (!motivo.isEmpty()) { problemas << QStringLiteral("• %1: %2").arg(lineas[i].platillo, motivo); indices << i; }
    }
    if (problemas.isEmpty()) return true;
    const bool quitar = Dialogos::confirmar(this, QStringLiteral("Algunos productos ya no están disponibles"),
                                            problemas.join('\n') + QStringLiteral("\n\n¿Quieres quitarlos del carrito para continuar?"),
                                            QStringLiteral("Quitar y revisar"));
    if (quitar) {
        for (int k = indices.size() - 1; k >= 0; --k) m_carrito->eliminar(indices[k]);
        actualizarResumen();
        m_aviso->mostrar(AvisoEnLinea::Info, m_carrito->vacio() ? QStringLiteral("Tu carrito está vacío.")
                                                                : QStringLiteral("Se quitaron los productos agotados. Revisa el resumen y confirma de nuevo."));
    }
    return false;
}

void PantallaCheckout::confirmar()
{
    if (m_procesando) return;   // evita doble clic
    m_aviso->ocultar();
    if (m_carrito->vacio()) { m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Tu carrito está vacío.")); return; }
    Direccion direccion;
    if (modalidad() == Modalidad::Domicilio) {
        if (m_usarOtra->isChecked()) {
            if (!m_otraDireccion->validar()) {
                m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Captura una dirección de entrega válida."));
                return;
            }
            direccion = m_otraDireccion->direccion();
        } else {
            direccion = m_cliente.direccion;
        }
        if (direccion.vacia()) { m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Captura la dirección de envío.")); return; }
    }
    if (m_pago->checkedId() < 0) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Seleccione un método de pago para continuar"));
        return;
    }
    if (!revalidarDisponibilidad()) return;

    m_procesando = true;
    m_confirmar->setEnabled(false);
    m_confirmar->setText(QStringLiteral("Registrando…"));

    PedidoVista pedido;
    pedido.cliente = m_cliente.nombre;
    pedido.telefonoCliente = m_cliente.telefono;
    pedido.modalidad = modalidad();
    pedido.direccion = direccion;
    pedido.metodoPago = static_cast<MetodoPago>(m_pago->checkedId());
    for (const auto &l : m_carrito->lineas()) {
        LineaPedidoVista lp;
        lp.platillo = l.platillo;
        lp.extras = l.extras;
        lp.cantidad = l.cantidad;
        lp.precioUnitario = l.precioUnitario();
        lp.notas = l.notas;
        pedido.lineas << lp;
    }
    pedido.subtotal = m_carrito->subtotal();
    pedido.envio = pedido.modalidad == Modalidad::Domicilio ? Config::COSTO_ENVIO_CENTAVOS : 0;
    pedido.total = pedido.subtotal + pedido.envio;
    const PedidoVista registrado = DatosDemo::instancia().registrarPedido(pedido);
    m_procesando = false;
    m_confirmar->setEnabled(true);
    m_confirmar->setText(QStringLiteral("Confirmar pedido"));
    emit pedidoConfirmado(registrado);
}
