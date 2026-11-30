#include "PantallaMenu.h"
#include "ui/Componentes.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "demo/DatosDemo.h"
#include <QAction>
#include <QBoxLayout>
#include <QButtonGroup>
#include <QGridLayout>
#include <QLineEdit>
#include <QPainter>
#include <QPainterPath>
#include <QScrollArea>
#include <QStackedWidget>

namespace {

// Zona ilustrada de la tarjeta: degradado cálido con el icono de la categoría.
class PortadaPlatillo : public QWidget
{
public:
    PortadaPlatillo(const QString &icono, int tono, bool agotado, QWidget *padre)
        : QWidget(padre), m_icono(icono), m_tono(tono), m_agotado(agotado)
    {
        setFixedHeight(118);
    }
protected:
    void paintEvent(QPaintEvent *) override
    {
        // Un tono propio por categoría: inicio, fin del degradado y color del icono.
        static const char *tonos[][3] = {
            {"#FDE3CF", "#F8C68C", Paleta::Rojo},          // Burgers: naranja dorado
            {"#FBDCD4", "#F3B09F", Paleta::RojoOscuro},    // Wings: rojo
            {"#FFF2CF", "#F9D682", "#B26A00"},             // Drinks: amarillo
            {"#FDE8DC", "#F6C2A6", "#C4551A"}};            // Desserts: melocotón
        const auto &par = tonos[(qMax(1, m_tono) - 1) % 4];
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QPainterPath forma;
        const QRectF r = rect();
        const qreal radio = 13;
        forma.moveTo(r.left(), r.bottom());
        forma.lineTo(r.left(), r.top() + radio);
        forma.quadTo(r.topLeft(), QPointF(r.left() + radio, r.top()));
        forma.lineTo(r.right() - radio, r.top());
        forma.quadTo(r.topRight(), QPointF(r.right(), r.top() + radio));
        forma.lineTo(r.right(), r.bottom());
        forma.closeSubpath();
        QLinearGradient g(r.topLeft(), r.bottomRight());
        g.setColorAt(0, Paleta::color(par[0]));
        g.setColorAt(1, Paleta::color(par[1]));
        p.fillPath(forma, g);
        // Patrón sutil de puntos y anillos decorativos.
        p.save();
        p.setClipPath(forma);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 255, 255, 70));
        for (qreal y = 10; y < r.height(); y += 16)
            for (qreal x = (int(y / 16) % 2) ? 8 : 16; x < r.width(); x += 16) p.drawEllipse(QPointF(x, y), 1.4, 1.4);
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor(255, 255, 255, 90), 2));
        p.drawEllipse(QPointF(r.right() - 18, r.top() + 14), 34, 34);
        p.drawEllipse(QPointF(r.left() + 20, r.bottom() - 6), 24, 24);
        p.restore();
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 255, 255, 215));
        p.drawEllipse(r.center(), 40, 40);
        const QColor acento = m_agotado ? Paleta::color(Paleta::Texto3) : Paleta::color(par[2]);
        const QPixmap icono = Iconos::pixmap(m_icono, acento, 44);
        p.drawPixmap(QPointF(r.center().x() - 22, r.center().y() - 22), icono);
        if (m_agotado) p.fillPath(forma, QColor(245, 237, 227, 110));
    }
private:
    QString m_icono;
    int m_tono;
    bool m_agotado;
};

QWidget *crearTarjeta(const PlatilloVista &p, QWidget *padre, PantallaMenu *menu)
{
    auto *tarjeta = new Tarjeta(padre, 0, 0);
    tarjeta->setMinimumWidth(240);
    tarjeta->setFixedHeight(318);
    tarjeta->setAccessibleName(p.nombre);
    auto *c = tarjeta->contenido();
    auto *portada = new PortadaPlatillo(p.iconoCategoria, p.categoriaId, !p.disponible, tarjeta);
    c->addWidget(portada);
    if (!p.disponible) {
        auto *agotado = new InsigniaEstado(portada);
        agotado->setPersonalizada(QStringLiteral("Producto temporalmente agotado"), Paleta::Superficie, Paleta::Error);
        agotado->move(12, 12);
    }

    auto *cuerpo = new QVBoxLayout;
    cuerpo->setContentsMargins(16, 14, 16, 16);
    cuerpo->setSpacing(6);
    auto *categoria = crearEtiqueta(p.categoria.toUpper(), "eyebrow", tarjeta);
    cuerpo->addWidget(categoria);
    auto *nombre = crearEtiqueta(p.nombre, QString(), tarjeta);
    nombre->setStyleSheet(QStringLiteral("font-size:16px; font-weight:700;"));
    nombre->setWordWrap(true);
    cuerpo->addWidget(nombre);
    auto *desc = crearEtiqueta(p.descripcion, "tenue", tarjeta);
    desc->setWordWrap(true);
    desc->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    desc->setMaximumHeight(desc->fontMetrics().lineSpacing() * 3 + 2);
    desc->setToolTip(p.descripcion);
    cuerpo->addWidget(desc, 1);
    const int nExtras = DatosDemo::instancia().extrasDe(p.id).size();
    cuerpo->addWidget(crearEtiqueta(nExtras > 0 ? QStringLiteral("Personalizable · %1 extras").arg(nExtras)
                                                : QStringLiteral("Sin extras"), "muyTenue", tarjeta));
    auto *pie = new QHBoxLayout;
    auto *precio = crearEtiqueta(Dinero::formato(p.precioBase), "importe", tarjeta);
    precio->setStyleSheet(QStringLiteral("font-size:16px; color:%1;").arg(p.disponible ? Paleta::Rojo : Paleta::Texto3));
    pie->addWidget(precio, 1);
    auto *agregar = crearBoton(p.disponible ? QStringLiteral("Agregar") : QStringLiteral("Agotado"),
                               p.disponible ? TipoBoton::Primario : TipoBoton::Secundario,
                               p.disponible ? QStringLiteral("agregar") : QString(), tarjeta);
    agregar->setEnabled(p.disponible);
    agregar->setAccessibleName(QStringLiteral("Agregar %1").arg(p.nombre));
    agregar->setToolTip(p.disponible ? QStringLiteral("Personalizar y agregar al carrito")
                                     : QStringLiteral("Producto temporalmente agotado"));
    pie->addWidget(agregar);
    cuerpo->addLayout(pie);
    c->addLayout(cuerpo);
    const int id = p.id;
    QObject::connect(agregar, &QPushButton::clicked, menu, [menu, id] { emit menu->platilloElegido(id); });
    return tarjeta;
}

}

PantallaMenu::PantallaMenu(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(16);

    auto *encabezado = new EncabezadoPagina(QStringLiteral("¿Qué se te antoja hoy?"),
                                            QStringLiteral("Elige una categoría o busca tu platillo por nombre."), this);
    m_busqueda = new QLineEdit(this);
    m_busqueda->setPlaceholderText(QStringLiteral("Buscar platillo…"));
    m_busqueda->setClearButtonEnabled(true);
    m_busqueda->setMaxLength(60);
    m_busqueda->setMinimumWidth(260);
    m_busqueda->setAccessibleName(QStringLiteral("Buscar platillo por nombre"));
    m_busqueda->addAction(Iconos::icono(QStringLiteral("buscar"), Paleta::color(Paleta::Texto3)), QLineEdit::LeadingPosition);
    encabezado->acciones()->addWidget(m_busqueda);
    auto *actualizar = crearBotonActualizar(QStringLiteral("Actualizar menú: vuelve a consultar disponibilidad y precios"), this);
    encabezado->acciones()->addWidget(actualizar);
    col->addWidget(encabezado);

    m_chips = new QHBoxLayout;
    m_chips->setSpacing(8);
    m_grupoChips = new QButtonGroup(this);
    m_grupoChips->setExclusive(true);
    col->addLayout(m_chips);

    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);
    m_ocultarAviso.setSingleShot(true);
    m_ocultarAviso.setInterval(4000);
    connect(&m_ocultarAviso, &QTimer::timeout, m_aviso, &AvisoEnLinea::ocultar);

    m_estados = new QStackedWidget(this);
    m_rejillaContenedor = new QWidget;
    auto *envoltura = new QVBoxLayout(m_rejillaContenedor);
    envoltura->setContentsMargins(0, 0, 8, 8);
    m_rejilla = new QGridLayout;
    m_rejilla->setSpacing(16);
    envoltura->addLayout(m_rejilla);
    envoltura->addStretch(1);
    m_estados->addWidget(envolverEnScroll(m_rejillaContenedor, m_estados));
    m_vacio = new EstadoVacio(QStringLiteral("buscar"), QString(), QString(), m_estados);
    auto *limpiar = m_vacio->agregarAccion(QStringLiteral("Ver todo el menú"), TipoBoton::Secundario);
    m_estados->addWidget(m_vacio);
    col->addWidget(m_estados, 1);

    connect(m_grupoChips, &QButtonGroup::idClicked, this, [this](int id) { m_categoria = id; filtrar(); });
    connect(m_busqueda, &QLineEdit::textChanged, this, &PantallaMenu::filtrar);
    connect(actualizar, &QToolButton::clicked, this, &PantallaMenu::recargar);
    connect(limpiar, &QPushButton::clicked, this, [this] {
        m_busqueda->clear();
        m_categoria = 0;
        reconstruirCategorias();
        filtrar();
    });
}

void PantallaMenu::recargar()
{
    reconstruirCategorias();
    filtrar();
}

void PantallaMenu::reconstruirCategorias()
{
    for (QAbstractButton *b : m_grupoChips->buttons()) { m_grupoChips->removeButton(b); b->hide(); b->deleteLater(); }
    while (QLayoutItem *item = m_chips->takeAt(0)) delete item;

    auto agregar = [this](int id, const QString &texto, const QString &icono) {
        auto *chip = new QPushButton(texto, this);
        chip->setObjectName("chip");
        chip->setCheckable(true);
        chip->setCursor(Qt::PointingHandCursor);
        chip->setIcon(Iconos::icono(icono, Paleta::color(Paleta::Rojo), Qt::white));
        chip->setIconSize(QSize(18, 18));
        chip->setChecked(id == m_categoria);
        m_grupoChips->addButton(chip, id);
        m_chips->addWidget(chip);
    };
    agregar(0, QStringLiteral("Todo"), QStringLiteral("menu"));
    bool existe = m_categoria == 0;
    for (const auto &c : DatosDemo::instancia().categorias(true)) {
        agregar(c.id, c.nombre, c.icono);
        existe |= c.id == m_categoria;
    }
    if (!existe) { m_categoria = 0; m_grupoChips->button(0)->setChecked(true); }
    m_chips->addStretch(1);
}

void PantallaMenu::filtrar()
{
    for (QWidget *t : m_tarjetas) { t->hide(); t->deleteLater(); }
    m_tarjetas.clear();
    const QList<PlatilloVista> lista = DatosDemo::instancia().platillos(m_categoria, m_busqueda->text(), true);
    if (lista.isEmpty()) {
        if (!m_busqueda->text().trimmed().isEmpty())
            m_vacio->setContenido(QStringLiteral("buscar"), QStringLiteral("No se encontraron productos que coincidan con tu búsqueda"),
                                  QStringLiteral("Prueba con otro nombre o revisa otra categoría."));
        else
            m_vacio->setContenido(QStringLiteral("menu"), QStringLiteral("Por ahora no hay platillos en esta categoría"),
                                  QStringLiteral("Explora las demás categorías del menú."));
        m_estados->setCurrentWidget(m_vacio);
        return;
    }
    for (const auto &p : lista) m_tarjetas << crearTarjeta(p, m_rejillaContenedor, this);
    m_columnasActuales = 0;
    acomodar();
    m_estados->setCurrentIndex(0);
}

int PantallaMenu::columnas() const
{
    return qBound(1, (m_estados->width() - 16) / 262, 5);
}

void PantallaMenu::acomodar()
{
    const int n = columnas();
    if (n == m_columnasActuales && m_rejilla->count() == m_tarjetas.size()) return;
    m_columnasActuales = n;
    while (QLayoutItem *item = m_rejilla->takeAt(0)) delete item;   // no destruye las tarjetas
    for (int i = 0; i < 6; ++i) m_rejilla->setColumnStretch(i, i < n ? 1 : 0);
    for (int i = 0; i < m_tarjetas.size(); ++i) m_rejilla->addWidget(m_tarjetas[i], i / n, i % n);
}

void PantallaMenu::resizeEvent(QResizeEvent *evento)
{
    QWidget::resizeEvent(evento);
    acomodar();
}

void PantallaMenu::mostrarConfirmacion(const QString &texto)
{
    m_aviso->mostrar(AvisoEnLinea::Exito, texto);
    m_ocultarAviso.start();
}

void PantallaMenu::mostrarErrorCarga()
{
    for (QWidget *t : m_tarjetas) { t->hide(); t->deleteLater(); }
    m_tarjetas.clear();
    m_vacio->setContenido(QStringLiteral("alerta"), QStringLiteral("Error al cargar el menú, intente nuevamente"),
                          QStringLiteral("Revisa tu conexión y pulsa Actualizar."));
    m_estados->setCurrentWidget(m_vacio);
}
