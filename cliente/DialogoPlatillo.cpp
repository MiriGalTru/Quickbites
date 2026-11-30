#include "DialogoPlatillo.h"
#include "ui/Componentes.h"
#include "ui/Tema.h"
#include "Configuracion.h"
#include <QBoxLayout>
#include <QCheckBox>
#include <QPlainTextEdit>

DialogoPlatillo::DialogoPlatillo(const PlatilloVista &platillo, const QList<ExtraVista> &extras, QWidget *padre)
    : DialogoBase(platillo.nombre, platillo.descripcion, padre,
                  platillo.iconoCategoria.isEmpty() ? QStringLiteral("menu") : platillo.iconoCategoria),
      m_platillo(platillo)
{
    setMinimumWidth(520);
    auto *base = new QHBoxLayout;
    base->addWidget(crearEtiqueta(QStringLiteral("Precio base"), "tenue", this), 1);
    base->addWidget(crearEtiqueta(Dinero::formato(platillo.precioBase), "importe", this));
    cuerpo()->addLayout(base);
    cuerpo()->addWidget(crearSeparador(this));

    cuerpo()->addWidget(crearEtiqueta(QStringLiteral("Extras"), "seccion", this));
    if (extras.isEmpty()) {
        cuerpo()->addWidget(crearEtiqueta(QStringLiteral("Este platillo no tiene extras disponibles."), "tenue", this));
    } else {
        auto *lista = new QFrame(this);
        lista->setObjectName("tarjetaSuave");
        auto *l = new QVBoxLayout(lista);
        l->setContentsMargins(14, 8, 14, 8);
        l->setSpacing(2);
        for (const auto &e : extras) {
            auto *fila = new QHBoxLayout;
            auto *casilla = new QCheckBox(e.nombre, lista);
            casilla->setEnabled(e.disponible);
            casilla->setMinimumHeight(34);
            casilla->setCursor(Qt::PointingHandCursor);
            fila->addWidget(casilla, 1);
            auto *precio = crearEtiqueta(e.disponible ? QStringLiteral("+ %1").arg(Dinero::formato(e.precio)) : QStringLiteral("Agotado"),
                                         e.disponible ? "importe" : "muyTenue", lista);
            fila->addWidget(precio);
            l->addLayout(fila);
            if (e.disponible) {
                m_extras.append({casilla, e});
                connect(casilla, &QCheckBox::toggled, this, &DialogoPlatillo::recalcular);
            } else {
                casilla->setToolTip(QStringLiteral("Este extra está agotado por hoy"));
            }
        }
        cuerpo()->addWidget(lista);
    }

    auto *filaCantidad = new QHBoxLayout;
    auto *textoCantidad = new QVBoxLayout;
    textoCantidad->setSpacing(0);
    textoCantidad->addWidget(crearEtiqueta(QStringLiteral("Cantidad"), "seccion", this));
    textoCantidad->addWidget(crearEtiqueta(QStringLiteral("De 1 a %1 unidades").arg(Config::CANTIDAD_MAXIMA_LINEA), "muyTenue", this));
    filaCantidad->addLayout(textoCantidad, 1);
    m_cantidad = new SelectorCantidad(this);
    m_cantidad->setRango(1, Config::CANTIDAD_MAXIMA_LINEA);
    m_cantidad->setValor(1);
    filaCantidad->addWidget(m_cantidad);
    cuerpo()->addLayout(filaCantidad);

    m_notas = new QPlainTextEdit(this);
    m_notas->setPlaceholderText(QStringLiteral("Ej. sin cebolla, salsa aparte, término de la carne…"));
    m_notas->setFixedHeight(76);
    m_notas->setTabChangesFocus(true);
    auto *filaNotas = new FilaCampo(QStringLiteral("Notas para cocina (opcional)"), m_notas, QString(), this);
    cuerpo()->addWidget(filaNotas);
    m_contador = crearEtiqueta(QString(), "muyTenue", this);
    m_contador->setAlignment(Qt::AlignRight);
    cuerpo()->addWidget(m_contador);
    connect(m_notas, &QPlainTextEdit::textChanged, this, [this] {
        const QString texto = m_notas->toPlainText();
        if (texto.size() > Config::NOTAS_MAXIMO) {
            const QSignalBlocker bloqueo(m_notas);
            m_notas->setPlainText(texto.left(Config::NOTAS_MAXIMO));
            m_notas->moveCursor(QTextCursor::End);
        }
        m_contador->setText(QStringLiteral("%1/%2").arg(m_notas->toPlainText().size()).arg(Config::NOTAS_MAXIMO));
    });

    auto *resumen = new QFrame(this);
    resumen->setObjectName("tarjetaSuave");
    auto *r = new QHBoxLayout(resumen);
    r->setContentsMargins(16, 12, 16, 12);
    auto *izquierda = new QVBoxLayout;
    izquierda->setSpacing(0);
    izquierda->addWidget(crearEtiqueta(QStringLiteral("Subtotal"), "tenue", resumen));
    m_unitario = crearEtiqueta(QString(), "muyTenue", resumen);
    izquierda->addWidget(m_unitario);
    r->addLayout(izquierda, 1);
    m_subtotal = crearEtiqueta(QString(), "importeGrande", resumen);
    r->addWidget(m_subtotal);
    cuerpo()->addWidget(resumen);

    auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
    m_agregar = agregarBoton(QStringLiteral("Agregar al carrito"), TipoBoton::Primario, QStringLiteral("carrito"));
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_agregar, &QPushButton::clicked, this, [this] {
        aviso()->ocultar();
        accept();
    });
    connect(m_cantidad, &SelectorCantidad::valorCambiado, this, &DialogoPlatillo::recalcular);
    m_contador->setText(QStringLiteral("0/%1").arg(Config::NOTAS_MAXIMO));
    recalcular();
}

LineaCarrito DialogoPlatillo::linea() const
{
    LineaCarrito l;
    l.platilloId = m_platillo.id;
    l.platillo = m_platillo.nombre;
    l.iconoCategoria = m_platillo.iconoCategoria;
    l.precioBase = m_platillo.precioBase;
    for (const auto &par : m_extras)
        if (par.first->isChecked()) l.extras << ExtraElegido{par.second.id, par.second.nombre, par.second.precio};
    l.cantidad = m_cantidad->valor();
    l.notas = m_notas->toPlainText().trimmed();
    return l;
}

void DialogoPlatillo::recalcular()
{
    const LineaCarrito l = linea();
    m_unitario->setText(QStringLiteral("%1 c/u × %2").arg(Dinero::formato(l.precioUnitario())).arg(l.cantidad));
    m_subtotal->setText(Dinero::formato(l.subtotal()));
}

void DialogoPlatillo::mostrarError(const QString &texto)
{
    aviso()->mostrar(AvisoEnLinea::Error, texto);
}
