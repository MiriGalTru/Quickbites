#include "PantallaInicio.h"
#include "Componentes.h"
#include "Iconos.h"
#include "LogoQuickBites.h"
#include "Tema.h"
#include <QBoxLayout>
#include <QKeyEvent>
#include <QKeySequence>
#include <QPainter>
#include <QShortcut>

namespace {

// Tarjeta clicable de módulo: Enter y Espacio la activan igual que el clic.
class TarjetaModulo : public QPushButton
{
public:
    TarjetaModulo(int numero, const QString &icono, const QString &titulo, const QString &descripcion, QWidget *padre)
        : QPushButton(padre)
    {
        setObjectName("tarjetaModulo");
        setCursor(Qt::PointingHandCursor);
        setFixedSize(280, 318);
        setAccessibleName(QStringLiteral("Entrar como %1").arg(titulo));
        setAccessibleDescription(descripcion);
        setToolTip(QStringLiteral("%1 (tecla %2)").arg(titulo).arg(numero));

        auto *col = new QVBoxLayout(this);
        col->setContentsMargins(26, 24, 26, 24);
        col->setSpacing(10);
        auto *arriba = new QHBoxLayout;
        auto *circulo = new QLabel(this);
        circulo->setFixedSize(72, 72);
        circulo->setAlignment(Qt::AlignCenter);
        circulo->setStyleSheet(QStringLiteral("background: qlineargradient(x1:0,y1:0,x2:1,y2:1, stop:0 %1, stop:1 %2);"
                                              "border-radius: 22px;").arg(Paleta::Rojo, Paleta::Naranja));
        circulo->setPixmap(Iconos::pixmap(icono, Qt::white, 36));
        arriba->addWidget(circulo);
        arriba->addStretch(1);
        auto *tecla = crearEtiqueta(QString::number(numero), QString(), this);
        tecla->setFixedSize(30, 30);
        tecla->setAlignment(Qt::AlignCenter);
        tecla->setStyleSheet(QStringLiteral("background:%1; color:%2; border-radius:8px; font-weight:800;")
                                 .arg(Paleta::AmarilloSuave, "#865800"));
        arriba->addWidget(tecla, 0, Qt::AlignTop);
        col->addLayout(arriba);
        col->addSpacing(8);
        auto *t = crearEtiqueta(titulo, QString(), this);
        t->setWordWrap(true);
        t->setStyleSheet(QStringLiteral("font-size:21px; font-weight:800;"));
        col->addWidget(t);
        auto *d = crearEtiqueta(descripcion, "tenue", this);
        d->setWordWrap(true);
        col->addWidget(d);
        col->addStretch(1);
        auto *entrar = crearEtiqueta(QStringLiteral("Entrar  →"), QString(), this);
        entrar->setStyleSheet(QStringLiteral("color:%1; font-weight:800;").arg(Paleta::Rojo));
        col->addWidget(entrar);
        for (QLabel *l : findChildren<QLabel *>()) l->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
protected:
    void keyPressEvent(QKeyEvent *e) override
    {
        if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) { click(); return; }
        QPushButton::keyPressEvent(e);
    }
};

}

PantallaInicio::PantallaInicio(QWidget *padre) : QWidget(padre)
{
    setStyleSheet(QStringLiteral(
        "QPushButton#tarjetaModulo { background:#FFFFFF; border:3px solid transparent; border-radius:22px; text-align:left; }"
        "QPushButton#tarjetaModulo:hover { border-color:%1; }"
        "QPushButton#tarjetaModulo:focus { border-color:%1; }"
        "QPushButton#tarjetaModulo:pressed { background:%2; }").arg(Paleta::Amarillo, Paleta::AmarilloSuave));

    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(48, 36, 48, 30);
    col->setSpacing(0);
    auto *marca = new QHBoxLayout;
    marca->setSpacing(12);
    marca->addWidget(new LogoQuickBites(52, this));
    marca->addWidget(LogoQuickBites::marcaTexto(22, true, this));
    marca->addStretch(1);
    col->addLayout(marca);
    col->addStretch(2);

    auto *chip = crearEtiqueta(QStringLiteral("BIENVENIDO"), QString(), this);
    chip->setStyleSheet(QStringLiteral("background:rgba(255,255,255,0.16); color:#FFFFFF; border-radius:12px;"
                                       "padding:5px 12px; font-size:11px; font-weight:800; letter-spacing:1px;"));
    col->addWidget(chip, 0, Qt::AlignHCenter);
    col->addSpacing(14);
    auto *titulo = crearEtiqueta(QStringLiteral("¿Cómo quieres entrar hoy?"), QString(), this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(QStringLiteral("color:#FFFFFF; font-size:34px; font-weight:800;"));
    col->addWidget(titulo);
    col->addSpacing(8);
    auto *sub = crearEtiqueta(QStringLiteral("Elige tu módulo para iniciar sesión."), QString(), this);
    sub->setAlignment(Qt::AlignCenter);
    sub->setStyleSheet(QStringLiteral("color:#FFE7D6; font-size:15px;"));
    col->addWidget(sub);
    col->addSpacing(30);

    struct Datos { Modulo modulo; const char *icono; QString titulo; QString descripcion; };
    const QList<Datos> modulos = {
        {Modulo::Cliente, "carrito", QStringLiteral("Cliente"),
         QStringLiteral("Explora el menú, personaliza tus platillos, paga y sigue tu pedido.")},
        {Modulo::Cocina, "cocina", QStringLiteral("Administración/Cocina"),
         QStringLiteral("Recibe comandas, gestiona el catálogo, el personal y los reportes.")},
        {Modulo::Repartidor, "moto", QStringLiteral("Repartidor"),
         QStringLiteral("Consulta tus entregas asignadas y confirma cada entrega.")},
    };
    auto *fila = new QHBoxLayout;
    fila->setSpacing(24);
    fila->addStretch(1);
    for (int i = 0; i < modulos.size(); ++i) {
        const Datos &m = modulos[i];
        auto *tarjeta = new TarjetaModulo(i + 1, QString::fromLatin1(m.icono), m.titulo, m.descripcion, this);
        if (i == 0) m_primera = tarjeta;
        fila->addWidget(tarjeta);
        const Modulo modulo = m.modulo;
        connect(tarjeta, &QPushButton::clicked, this, [this, modulo] { emit moduloElegido(modulo); });
        auto *atajo = new QShortcut(QKeySequence(Qt::Key_1 + i), this);
        atajo->setContext(Qt::WidgetWithChildrenShortcut);
        connect(atajo, &QShortcut::activated, this, [this, modulo] { emit moduloElegido(modulo); });
    }
    fila->addStretch(1);
    col->addLayout(fila);
    col->addStretch(3);
    auto *pie = crearEtiqueta(QStringLiteral("Atajos de teclado: 1 Cliente · 2 Administración/Cocina · 3 Repartidor"), QString(), this);
    pie->setAlignment(Qt::AlignCenter);
    pie->setStyleSheet(QStringLiteral("color:rgba(255,255,255,0.75); font-size:12px;"));
    col->addWidget(pie);
}

void PantallaInicio::enfocar()
{
    if (m_primera) m_primera->setFocus();
}

void PantallaInicio::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    QLinearGradient g(rect().topLeft(), rect().bottomRight());
    g.setColorAt(0.0, Paleta::color(Paleta::RojoOscuro));
    g.setColorAt(0.55, Paleta::color(Paleta::Rojo));
    g.setColorAt(1.0, Paleta::color(Paleta::Naranja));
    p.fillRect(rect(), g);
    QColor amarillo = Paleta::color(Paleta::Amarillo);
    amarillo.setAlpha(40);
    p.setPen(Qt::NoPen);
    p.setBrush(amarillo);
    p.drawEllipse(QPointF(width() * 0.95, height() * 0.05), width() * 0.22, width() * 0.22);
    amarillo.setAlpha(28);
    p.setBrush(amarillo);
    p.drawEllipse(QPointF(width() * 0.02, height() * 1.0), width() * 0.28, width() * 0.28);
}
