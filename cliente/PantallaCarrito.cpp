#include "PantallaCarrito.h"
#include "modelo/Carrito.h"
#include "ui/Componentes.h"
#include "ui/Dialogos.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "Configuracion.h"
#include <QBoxLayout>
#include <QScrollArea>
#include <QStackedWidget>

PantallaCarrito::PantallaCarrito(Carrito *carrito, QWidget *padre) : QWidget(padre), m_carrito(carrito)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(18);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Tu carrito"),
                                            QStringLiteral("Revisa tus platillos y cantidades antes de pagar."), this);
    m_vaciar = crearBoton(QStringLiteral("Vaciar carrito"), TipoBoton::Peligro, QStringLiteral("eliminar"), this);
    encabezado->acciones()->addWidget(m_vaciar);
    col->addWidget(encabezado);

    m_estados = new QStackedWidget(this);
    // ---- Con productos
    auto *contenido = new QWidget;
    auto *fila = new QHBoxLayout(contenido);
    fila->setContentsMargins(0, 0, 0, 0);
    fila->setSpacing(20);
    auto *lienzo = new QWidget;
    m_lineas = new QVBoxLayout(lienzo);
    m_lineas->setContentsMargins(0, 0, 8, 0);
    m_lineas->setSpacing(12);
    fila->addWidget(envolverEnScroll(lienzo, contenido), 1);

    auto *resumen = new Tarjeta(contenido, 22, 12);
    resumen->setFixedWidth(330);
    auto *r = resumen->contenido();
    r->addWidget(crearEtiqueta(QStringLiteral("Resumen"), "seccion", resumen));
    auto fila2 = [&](const QString &t, QLabel *&valor) {
        auto *f = new QHBoxLayout;
        f->addWidget(crearEtiqueta(t, "tenue", resumen), 1);
        valor = crearEtiqueta(QString(), "importe", resumen);
        f->addWidget(valor);
        r->addLayout(f);
    };
    fila2(QStringLiteral("Artículos"), m_articulos);
    fila2(QStringLiteral("Subtotal"), m_subtotal);
    m_subtotal->setObjectName("importeGrande");
    auto *nota = crearEtiqueta(QStringLiteral("El costo de envío se suma al elegir «A domicilio» en el siguiente paso. "
                                              "Precios con IVA incluido."), "muyTenue", resumen);
    nota->setWordWrap(true);
    r->addWidget(nota);
    m_aviso = new AvisoEnLinea(resumen);
    r->addWidget(m_aviso);
    r->addSpacing(4);
    auto *continuar = crearBoton(QStringLiteral("Continuar al pago"), TipoBoton::Primario, QStringLiteral("avanzar"), resumen);
    continuar->setLayoutDirection(Qt::RightToLeft);
    continuar->setMinimumHeight(44);
    auto *seguir = crearBoton(QStringLiteral("Seguir comprando"), TipoBoton::Secundario, QStringLiteral("menu"), resumen);
    r->addWidget(continuar);
    r->addWidget(seguir);
    r->addStretch(1);
    fila->addWidget(resumen, 0, Qt::AlignTop);
    m_estados->addWidget(contenido);

    // ---- Vacío
    auto *vacio = new EstadoVacio(QStringLiteral("carrito"), QStringLiteral("Tu carrito está vacío"),
                                  QStringLiteral("Agrega platillos desde el menú para comenzar tu pedido."), m_estados);
    auto *verMenu = vacio->agregarAccion(QStringLiteral("Ver el menú"));
    m_estados->addWidget(vacio);
    col->addWidget(m_estados, 1);

    connect(continuar, &QPushButton::clicked, this, [this] {
        if (m_carrito->vacio()) { m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Tu carrito está vacío.")); return; }
        emit continuarSolicitado();
    });
    connect(seguir, &QPushButton::clicked, this, &PantallaCarrito::irAlMenu);
    connect(verMenu, &QPushButton::clicked, this, &PantallaCarrito::irAlMenu);
    connect(m_vaciar, &QPushButton::clicked, this, [this] {
        if (Dialogos::confirmar(this, QStringLiteral("¿Vaciar el carrito?"),
                                QStringLiteral("Se quitarán los %1 producto(s) del carrito. Esta acción no se puede deshacer.")
                                    .arg(m_carrito->articulos()),
                                QStringLiteral("Vaciar carrito"), true))
            m_carrito->vaciar();
    });
    connect(m_carrito, &Carrito::cambiado, this, &PantallaCarrito::reconstruir);
    reconstruir();
}

void PantallaCarrito::reconstruir()
{
    if (m_soloImportes) {
        m_articulos->setText(QString::number(m_carrito->articulos()));
        m_subtotal->setText(Dinero::formato(m_carrito->subtotal()));
        return;
    }
    while (QLayoutItem *item = m_lineas->takeAt(0)) {
        if (item->widget()) { item->widget()->hide(); item->widget()->deleteLater(); }
        delete item;
    }
    m_vaciar->setVisible(!m_carrito->vacio());
    m_aviso->ocultar();
    if (m_carrito->vacio()) { m_estados->setCurrentIndex(1); return; }
    m_estados->setCurrentIndex(0);

    const auto &lineas = m_carrito->lineas();
    for (int i = 0; i < lineas.size(); ++i) {
        const LineaCarrito &l = lineas[i];
        auto *tarjeta = new Tarjeta(nullptr, 16, 0);
        auto *f = new QHBoxLayout;
        f->setSpacing(14);
        auto *ic = new QLabel(tarjeta);
        ic->setFixedSize(52, 52);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet(QStringLiteral("background:%1; border-radius:12px;").arg(Paleta::NaranjaSuave));
        ic->setPixmap(Iconos::pixmap(l.iconoCategoria.isEmpty() ? QStringLiteral("menu") : l.iconoCategoria,
                                     Paleta::color(Paleta::Rojo), 26));
        f->addWidget(ic, 0, Qt::AlignTop);
        auto *datos = new QVBoxLayout;
        datos->setSpacing(3);
        auto *nombre = crearEtiqueta(l.platillo, QString(), tarjeta);
        nombre->setStyleSheet(QStringLiteral("font-weight:700; font-size:15px;"));
        nombre->setWordWrap(true);
        datos->addWidget(nombre);
        auto *extras = crearEtiqueta(l.extras.isEmpty() ? QStringLiteral("Sin extras") : QStringLiteral("Extras: ") + l.textoExtras(),
                                     "muyTenue", tarjeta);
        extras->setWordWrap(true);
        datos->addWidget(extras);
        if (!l.notas.isEmpty()) {
            auto *notas = crearEtiqueta(QStringLiteral("Nota: ") + l.notas, "nota", tarjeta);
            notas->setWordWrap(true);
            datos->addWidget(notas);
        }
        datos->addWidget(crearEtiqueta(QStringLiteral("%1 c/u").arg(Dinero::formato(l.precioUnitario())), "tenue", tarjeta));
        f->addLayout(datos, 1);

        auto *cantidad = new SelectorCantidad(tarjeta);
        cantidad->setRango(1, Config::CANTIDAD_MAXIMA_LINEA);
        cantidad->setValor(l.cantidad);
        f->addWidget(cantidad, 0, Qt::AlignVCenter);
        auto *subtotal = crearEtiqueta(Dinero::formato(l.subtotal()), "importe", tarjeta);
        subtotal->setMinimumWidth(120);
        subtotal->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        f->addWidget(subtotal);
        auto *quitar = crearBotonIcono(QStringLiteral("eliminar"), QStringLiteral("Quitar del carrito"), tarjeta,
                                       Paleta::color(Paleta::Error));
        f->addWidget(quitar, 0, Qt::AlignVCenter);
        tarjeta->contenido()->addLayout(f);
        m_lineas->addWidget(tarjeta);

        connect(cantidad, &SelectorCantidad::valorCambiado, this, [this, i, subtotal](int v) {
            m_soloImportes = true;
            const QString error = m_carrito->modificarCantidad(i, v);
            m_soloImportes = false;
            if (!error.isEmpty()) { m_aviso->mostrar(AvisoEnLinea::Error, error); return; }
            m_aviso->ocultar();
            subtotal->setText(Dinero::formato(m_carrito->lineas().at(i).subtotal()));
        });
        const QString nombrePlatillo = l.platillo;
        connect(quitar, &QToolButton::clicked, this, [this, i, nombrePlatillo] {
            if (Dialogos::confirmar(this, QStringLiteral("¿Quitar del carrito?"),
                                    QStringLiteral("Se quitará «%1» del carrito.").arg(nombrePlatillo),
                                    QStringLiteral("Quitar"), true))
                m_carrito->eliminar(i);
        });
    }
    m_lineas->addStretch(1);
    m_articulos->setText(QString::number(m_carrito->articulos()));
    m_subtotal->setText(Dinero::formato(m_carrito->subtotal()));
}
