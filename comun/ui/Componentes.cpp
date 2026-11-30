#include "Componentes.h"
#include "Tema.h"
#include "Iconos.h"
#include <QAction>
#include <QBoxLayout>
#include <QEnterEvent>
#include <QPainter>
#include <QPainterPath>
#include <QResizeEvent>
#include <QScrollArea>
#include <QSpinBox>
#include <QStyle>

QPushButton *crearBoton(const QString &texto, TipoBoton tipo, const QString &icono, QWidget *padre)
{
    auto *b = new QPushButton(texto, padre);
    b->setCursor(Qt::PointingHandCursor);
    QColor colorIcono = Paleta::color(Paleta::Tinta);
    switch (tipo) {
    case TipoBoton::Primario: b->setObjectName("primario"); colorIcono = Qt::white; break;
    case TipoBoton::Peligro: b->setObjectName("peligro"); colorIcono = Paleta::color(Paleta::Error); break;
    case TipoBoton::Fantasma: b->setObjectName("fantasma"); colorIcono = Paleta::color(Paleta::Rojo); break;
    case TipoBoton::Enlace: b->setObjectName("enlace"); colorIcono = Paleta::color(Paleta::Rojo); break;
    case TipoBoton::Secundario: break;
    }
    if (!icono.isEmpty()) {
        b->setIcon(Iconos::icono(icono, colorIcono));
        b->setIconSize(QSize(18, 18));
    }
    return b;
}

QToolButton *crearBotonIcono(const QString &icono, const QString &ayuda, QWidget *padre, const QColor &color)
{
    auto *b = new QToolButton(padre);
    b->setObjectName("botonIcono");
    b->setIcon(Iconos::icono(icono, color.isValid() ? color : Paleta::color(Paleta::Texto2)));
    b->setIconSize(QSize(20, 20));
    b->setFixedSize(38, 38);
    b->setCursor(Qt::PointingHandCursor);
    b->setToolTip(ayuda);
    b->setAccessibleName(ayuda);
    b->setFocusPolicy(Qt::StrongFocus);
    return b;
}

QToolButton *crearBotonActualizar(const QString &ayuda, QWidget *padre)
{
    auto *b = crearBotonIcono(QStringLiteral("actualizar"), ayuda, padre);
    b->setAccessibleName(QStringLiteral("Actualizar"));
    b->setAccessibleDescription(ayuda);
    return b;
}

QLabel *crearEtiqueta(const QString &texto, const QString &estilo, QWidget *padre)
{
    auto *l = new QLabel(texto, padre);
    if (!estilo.isEmpty()) l->setObjectName(estilo);
    l->setTextFormat(Qt::PlainText);
    return l;
}

QLabel *crearIcono(const QString &icono, const QColor &color, int lado, QWidget *padre)
{
    auto *l = new QLabel(padre);
    l->setPixmap(Iconos::pixmap(icono, color, lado));
    l->setFixedSize(lado, lado);
    return l;
}

QFrame *crearSeparador(QWidget *padre)
{
    auto *s = new QFrame(padre);
    s->setObjectName("separador");
    s->setFrameShape(QFrame::NoFrame);
    return s;
}

namespace {
// Contenedor del área desplazable: nunca acepta menos alto que el que su
// contenido necesita al ancho actual, así el área desplaza en lugar de
// aplastar campos y textos con ajuste de línea.
class LienzoDesplazable : public QWidget
{
public:
    explicit LienzoDesplazable(QWidget *contenido)
    {
        setObjectName("lienzo");
        auto *l = new QVBoxLayout(this);
        l->setContentsMargins(0, 0, 0, 0);
        l->addWidget(contenido);
        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    }
    bool hasHeightForWidth() const override { return false; }
    QSize sizeHint() const override { return QSize(layout()->totalSizeHint().width(), altoNecesario()); }
    QSize minimumSizeHint() const override { return QSize(layout()->totalMinimumSize().width(), altoNecesario()); }
protected:
    void resizeEvent(QResizeEvent *e) override
    {
        QWidget::resizeEvent(e);
        if (e->oldSize().width() != width()) updateGeometry();
    }
private:
    int altoNecesario() const
    {
        int alto = layout()->totalSizeHint().height();
        if (layout()->hasHeightForWidth() && width() > 0) alto = qMax(alto, layout()->totalHeightForWidth(width()));
        return alto;
    }
};
}

QScrollArea *envolverEnScroll(QWidget *contenido, QWidget *padre)
{
    auto *area = new QScrollArea(padre);
    area->setWidgetResizable(true);
    area->setFrameShape(QFrame::NoFrame);
    area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    contenido->setObjectName("lienzo");
    area->setWidget(new LienzoDesplazable(contenido));
    area->viewport()->setAutoFillBackground(false);
    return area;
}

void repulir(QWidget *w)
{
    w->style()->unpolish(w);
    w->style()->polish(w);
    w->update();
}

void marcarError(QWidget *campo, bool error)
{
    if (!campo) return;
    if (campo->property("error").toBool() == error) return;
    campo->setProperty("error", error);
    repulir(campo);
}

// ---------------------------------------------------------------- Tarjeta
Tarjeta::Tarjeta(QWidget *padre, int margen, int espacio) : QFrame(padre)
{
    setObjectName("tarjeta");
    m_contenido = new QVBoxLayout(this);
    m_contenido->setContentsMargins(margen, margen, margen, margen);
    m_contenido->setSpacing(espacio);
}

// ---------------------------------------------------------- InsigniaEstado
InsigniaEstado::InsigniaEstado(QWidget *padre) : QLabel(padre)
{
    setAlignment(Qt::AlignCenter);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
}

void InsigniaEstado::setPersonalizada(const QString &texto, const char *fondo, const char *colorTexto)
{
    setText(texto);
    setStyleSheet(QStringLiteral("background:%1; color:%2; border-radius:11px; padding:3px 11px;"
                                 "font-weight:700; font-size:12px;").arg(fondo, colorTexto));
    setAccessibleName(QStringLiteral("Estado: %1").arg(texto));
}

void InsigniaEstado::setEstado(EstadoPedido estado)
{
    switch (estado) {
    case EstadoPedido::Recibido: setPersonalizada(textoEstado(estado), Paleta::AmarilloSuave, "#865800"); break;
    case EstadoPedido::EnPreparacion: setPersonalizada(textoEstado(estado), Paleta::NaranjaSuave, "#A4470F"); break;
    case EstadoPedido::Listo: setPersonalizada(textoEstado(estado), Paleta::InfoSuave, Paleta::Info); break;
    case EstadoPedido::EnCamino: setPersonalizada(textoEstado(estado), Paleta::RojoSuave, Paleta::RojoOscuro); break;
    case EstadoPedido::Entregado: setPersonalizada(textoEstado(estado), Paleta::ExitoSuave, Paleta::Exito); break;
    case EstadoPedido::Cancelado: setPersonalizada(textoEstado(estado), Paleta::GrisSuave, Paleta::Gris); break;
    }
}

// -------------------------------------------------------- EncabezadoPagina
EncabezadoPagina::EncabezadoPagina(const QString &titulo, const QString &subtitulo, QWidget *padre) : QWidget(padre)
{
    auto *fila = new QHBoxLayout(this);
    fila->setContentsMargins(0, 0, 0, 0);
    fila->setSpacing(12);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(2);
    auto *t = crearEtiqueta(titulo, "tituloPagina", this);
    t->setAccessibleName(titulo);
    m_subtitulo = crearEtiqueta(subtitulo, "subtituloPagina", this);
    m_subtitulo->setWordWrap(true);
    textos->addWidget(t);
    textos->addWidget(m_subtitulo);
    fila->addLayout(textos, 1);
    m_acciones = new QHBoxLayout;
    m_acciones->setSpacing(8);
    fila->addLayout(m_acciones);
}

void EncabezadoPagina::setSubtitulo(const QString &texto)
{
    m_subtitulo->setText(texto);
}

// ------------------------------------------------------------- EstadoVacio
EstadoVacio::EstadoVacio(const QString &icono, const QString &titulo, const QString &texto, QWidget *padre)
    : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(24, 40, 24, 40);
    col->setSpacing(10);
    col->setAlignment(Qt::AlignCenter);
    m_icono = new QLabel(this);
    m_icono->setFixedSize(72, 72);
    m_icono->setAlignment(Qt::AlignCenter);
    m_icono->setStyleSheet(QStringLiteral("background:%1; border-radius:36px;").arg(Paleta::NaranjaSuave));
    m_titulo = crearEtiqueta(QString(), "seccion", this);
    m_titulo->setAlignment(Qt::AlignCenter);
    m_titulo->setWordWrap(true);
    m_texto = crearEtiqueta(QString(), "tenue", this);
    m_texto->setAlignment(Qt::AlignCenter);
    m_texto->setWordWrap(true);
    m_texto->setMaximumWidth(460);
    col->addWidget(m_icono, 0, Qt::AlignHCenter);
    col->addSpacing(4);
    col->addWidget(m_titulo);
    col->addWidget(m_texto, 0, Qt::AlignHCenter);
    m_acciones = new QHBoxLayout;
    m_acciones->setSpacing(8);
    m_acciones->setAlignment(Qt::AlignCenter);
    col->addSpacing(6);
    col->addLayout(m_acciones);
    setContenido(icono, titulo, texto);
}

void EstadoVacio::setContenido(const QString &icono, const QString &titulo, const QString &texto)
{
    m_icono->setPixmap(Iconos::pixmap(icono, Paleta::color(Paleta::Naranja), 34));
    m_titulo->setText(titulo);
    m_texto->setText(texto);
    m_texto->setVisible(!texto.isEmpty());
}

QPushButton *EstadoVacio::agregarAccion(const QString &texto, TipoBoton tipo)
{
    auto *b = crearBoton(texto, tipo, QString(), this);
    m_acciones->addWidget(b);
    return b;
}

// ------------------------------------------------------------ AvisoEnLinea
AvisoEnLinea::AvisoEnLinea(QWidget *padre) : QLabel(padre)
{
    setWordWrap(true);
    setTextFormat(Qt::PlainText);
    setVisible(false);
}

void AvisoEnLinea::mostrar(Tipo tipo, const QString &texto)
{
    static const char *nombres[] = { "avisoError", "avisoExito", "avisoInfo", "avisoAlerta" };
    setObjectName(nombres[tipo]);
    setText(texto);
    setAccessibleName(texto);
    repulir(this);
    setVisible(!texto.isEmpty());
}

void AvisoEnLinea::ocultar()
{
    clear();
    setVisible(false);
}

// --------------------------------------------------------------- FilaCampo
FilaCampo::FilaCampo(const QString &etiqueta, QWidget *campo, const QString &ayuda, QWidget *padre)
    : QWidget(padre), m_campo(campo)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(5);
    auto *e = crearEtiqueta(etiqueta, "etiquetaCampo", this);
    e->setBuddy(campo);
    col->addWidget(e);
    campo->setParent(this);
    campo->setAccessibleName(etiqueta);
    col->addWidget(campo);
    m_ayuda = crearEtiqueta(ayuda, "ayudaCampo", this);
    m_ayuda->setWordWrap(true);
    m_ayuda->setVisible(!ayuda.isEmpty());
    col->addWidget(m_ayuda);
    m_error = crearEtiqueta(QString(), "errorCampo", this);
    m_error->setWordWrap(true);
    m_error->setVisible(false);
    col->addWidget(m_error);
}

void FilaCampo::setError(const QString &mensaje)
{
    m_error->setText(mensaje);
    m_error->setVisible(!mensaje.isEmpty());
    m_ayuda->setVisible(mensaje.isEmpty() && !m_ayuda->text().isEmpty());
    marcarError(m_campo, !mensaje.isEmpty());
}

void FilaCampo::setAyuda(const QString &ayuda)
{
    m_ayuda->setText(ayuda);
    m_ayuda->setVisible(!ayuda.isEmpty() && m_error->text().isEmpty());
}

// --------------------------------------------------------- CampoContrasena
CampoContrasena::CampoContrasena(QWidget *padre) : QLineEdit(padre)
{
    setEchoMode(QLineEdit::Password);
    setMaxLength(64);
    m_ver = addAction(Iconos::icono(QStringLiteral("ojo"), Paleta::color(Paleta::Texto2)), QLineEdit::TrailingPosition);
    m_ver->setToolTip(QStringLiteral("Mostrar contraseña"));
    connect(m_ver, &QAction::triggered, this, [this] {
        const bool oculta = echoMode() == QLineEdit::Password;
        setEchoMode(oculta ? QLineEdit::Normal : QLineEdit::Password);
        m_ver->setIcon(Iconos::icono(oculta ? QStringLiteral("ojo-cerrado") : QStringLiteral("ojo"),
                                     Paleta::color(Paleta::Texto2)));
        m_ver->setToolTip(oculta ? QStringLiteral("Ocultar contraseña") : QStringLiteral("Mostrar contraseña"));
    });
}

// -------------------------------------------------------- SelectorCantidad
SelectorCantidad::SelectorCantidad(QWidget *padre) : QWidget(padre)
{
    auto *fila = new QHBoxLayout(this);
    fila->setContentsMargins(0, 0, 0, 0);
    fila->setSpacing(6);
    auto crear = [this](const QString &icono, const QString &ayuda) {
        auto *b = new QToolButton(this);
        b->setObjectName("botonCantidad");
        b->setIcon(Iconos::icono(icono, Paleta::color(Paleta::Tinta)));
        b->setIconSize(QSize(16, 16));
        b->setFixedSize(34, 34);
        b->setToolTip(ayuda);
        b->setAccessibleName(ayuda);
        b->setCursor(Qt::PointingHandCursor);
        b->setAutoRepeat(true);
        return b;
    };
    m_menos = crear(QStringLiteral("menos"), QStringLiteral("Disminuir cantidad"));
    m_mas = crear(QStringLiteral("agregar"), QStringLiteral("Aumentar cantidad"));
    m_numero = new QSpinBox(this);
    m_numero->setObjectName("numeroCantidad");
    m_numero->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_numero->setAlignment(Qt::AlignCenter);
    m_numero->setFixedWidth(58);
    m_numero->setRange(1, 20);
    m_numero->setAccessibleName(QStringLiteral("Cantidad"));
    m_numero->setKeyboardTracking(false);
    fila->addWidget(m_menos);
    fila->addWidget(m_numero);
    fila->addWidget(m_mas);
    connect(m_menos, &QToolButton::clicked, m_numero, &QSpinBox::stepDown);
    connect(m_mas, &QToolButton::clicked, m_numero, &QSpinBox::stepUp);
    connect(m_numero, &QSpinBox::valueChanged, this, [this](int v) {
        actualizarBotones();
        emit valorCambiado(v);
    });
    actualizarBotones();
}

int SelectorCantidad::valor() const { return m_numero->value(); }

void SelectorCantidad::setValor(int v)
{
    const QSignalBlocker bloqueo(m_numero);
    m_numero->setValue(v);
    actualizarBotones();
}

void SelectorCantidad::setRango(int minimo, int maximo)
{
    m_numero->setRange(minimo, maximo);
    m_numero->setToolTip(QStringLiteral("Entre %1 y %2 unidades").arg(minimo).arg(maximo));
    actualizarBotones();
}

void SelectorCantidad::actualizarBotones()
{
    m_menos->setEnabled(m_numero->value() > m_numero->minimum());
    m_mas->setEnabled(m_numero->value() < m_numero->maximum());
}

// ------------------------------------------------------------- Interruptor
Interruptor::Interruptor(QWidget *padre) : QAbstractButton(padre)
{
    setCheckable(true);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

QSize Interruptor::sizeHint() const { return QSize(46, 26); }

void Interruptor::enterEvent(QEnterEvent *) { m_hover = true; update(); }
void Interruptor::leaveEvent(QEvent *) { m_hover = false; update(); }

void Interruptor::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF pista = QRectF(rect()).adjusted(2, 3, -2, -3);
    QColor fondo = isChecked() ? Paleta::color(Paleta::Exito) : Paleta::color(Paleta::BordeFuerte);
    if (!isEnabled()) fondo = Paleta::color(Paleta::Borde);
    else if (m_hover) fondo = fondo.darker(108);
    p.setPen(Qt::NoPen);
    p.setBrush(fondo);
    p.drawRoundedRect(pista, pista.height() / 2, pista.height() / 2);
    const qreal d = pista.height() - 4;
    const qreal x = isChecked() ? pista.right() - d - 2 : pista.left() + 2;
    p.setBrush(Qt::white);
    p.drawEllipse(QRectF(x, pista.top() + 2, d, d));
    if (hasFocus()) {
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(Paleta::color(Paleta::Naranja), 2));
        p.drawRoundedRect(QRectF(rect()).adjusted(1, 1, -1, -1), height() / 2.0, height() / 2.0);
    }
}

// -------------------------------------------------------------- LineaPasos
LineaPasos::LineaPasos(QWidget *padre) : QWidget(padre)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void LineaPasos::setPasos(const QStringList &pasos, int actual, bool cancelado)
{
    m_pasos = pasos;
    m_actual = actual;
    m_cancelado = cancelado;
    QStringList partes;
    for (int i = 0; i < pasos.size(); ++i)
        partes << QStringLiteral("%1%2").arg(pasos[i], i == actual ? QStringLiteral(" (actual)") : QString());
    setAccessibleName(QStringLiteral("Avance del pedido: ") + partes.join(QStringLiteral(", ")));
    updateGeometry();
    update();
}

QSize LineaPasos::sizeHint() const { return QSize(520, 66); }
QSize LineaPasos::minimumSizeHint() const { return QSize(300, 66); }

void LineaPasos::paintEvent(QPaintEvent *)
{
    if (m_pasos.isEmpty()) return;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const int n = m_pasos.size();
    const qreal ancho = width();
    const qreal paso = ancho / n;
    const qreal y = 16;
    const QColor hecho = m_cancelado ? Paleta::color(Paleta::Gris) : Paleta::color(Paleta::Rojo);
    const QColor pendiente = Paleta::color(Paleta::Borde);

    for (int i = 0; i < n - 1; ++i) {
        const qreal x1 = paso * i + paso / 2, x2 = paso * (i + 1) + paso / 2;
        p.setPen(QPen(i < m_actual ? hecho : pendiente, 3, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(x1 + 13, y), QPointF(x2 - 13, y));
    }
    QFont f = font();
    f.setPointSizeF(8.6);
    for (int i = 0; i < n; ++i) {
        const QPointF c(paso * i + paso / 2, y);
        const bool completado = i < m_actual;
        const bool actual = i == m_actual;
        if (completado) {
            p.setPen(Qt::NoPen);
            p.setBrush(hecho);
            p.drawEllipse(c, 11, 11);
            p.setPen(QPen(Qt::white, 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            QPainterPath marca;
            marca.moveTo(c + QPointF(-4.5, 0));
            marca.lineTo(c + QPointF(-1.2, 3.4));
            marca.lineTo(c + QPointF(5, -3.6));
            p.setBrush(Qt::NoBrush);
            p.drawPath(marca);
        } else if (actual) {
            const QColor acento = m_cancelado ? Paleta::color(Paleta::Gris) : Paleta::color(Paleta::Naranja);
            p.setPen(Qt::NoPen);
            p.setBrush(m_cancelado ? Paleta::color(Paleta::GrisSuave) : Paleta::color(Paleta::NaranjaSuave));
            p.drawEllipse(c, 13, 13);
            p.setBrush(acento);
            p.drawEllipse(c, 7, 7);
        } else {
            p.setPen(QPen(pendiente, 2.5));
            p.setBrush(Qt::white);
            p.drawEllipse(c, 10, 10);
        }
        f.setBold(actual);
        p.setFont(f);
        p.setPen(actual ? Paleta::color(Paleta::Tinta) : Paleta::color(completado ? Paleta::Texto2 : Paleta::Texto3));
        const QRectF zona(paso * i + 2, y + 18, paso - 4, 30);
        p.drawText(zona, Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, m_pasos[i]);
    }
}

// -------------------------------------------------------- IndicadorMetrica
IndicadorMetrica::IndicadorMetrica(const QString &titulo, const QString &icono, const char *color, QWidget *padre)
    : Tarjeta(padre, 14, 0)
{
    // Formato horizontal compacto: icono a la izquierda; título, valor y detalle a la derecha.
    auto *fila = new QHBoxLayout;
    fila->setSpacing(12);
    auto *ic = new QLabel(this);
    ic->setFixedSize(42, 42);
    ic->setAlignment(Qt::AlignCenter);
    QColor base = Paleta::color(color);
    QColor suave = base;
    suave.setAlpha(36);
    ic->setStyleSheet(QStringLiteral("background:%1; border-radius:12px;").arg(suave.name(QColor::HexArgb)));
    ic->setPixmap(Iconos::pixmap(icono, base, 22));
    fila->addWidget(ic, 0, Qt::AlignTop);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(0);
    textos->addWidget(crearEtiqueta(titulo, "tenue", this));
    m_valor = crearEtiqueta(QStringLiteral("—"), "metricaValor", this);
    textos->addWidget(m_valor);
    m_detalle = crearEtiqueta(QString(), "muyTenue", this);
    m_detalle->setWordWrap(true);
    m_detalle->setVisible(false);
    textos->addWidget(m_detalle);
    textos->addStretch(1);
    fila->addLayout(textos, 1);
    contenido()->addLayout(fila);
    setAccessibleName(titulo);
}

void IndicadorMetrica::setValor(const QString &valor, const QString &detalle)
{
    m_valor->setText(valor);
    m_detalle->setText(detalle);
    m_detalle->setVisible(!detalle.isEmpty());
}
