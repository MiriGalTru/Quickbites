#include "Dialogos.h"
#include "Tema.h"
#include "Iconos.h"
#include "LogoQuickBites.h"
#include <QBoxLayout>

DialogoBase::DialogoBase(const QString &titulo, const QString &subtitulo, QWidget *padre, const QString &icono)
    : QDialog(padre)
{
    setWindowTitle(titulo + QStringLiteral(" · QuickBites"));
    setWindowIcon(LogoQuickBites::iconoVentana());
    setModal(true);
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(26, 24, 26, 22);
    col->setSpacing(16);

    auto *cabecera = new QHBoxLayout;
    cabecera->setSpacing(14);
    if (!icono.isEmpty()) {
        auto *ic = new QLabel(this);
        ic->setFixedSize(44, 44);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet(QStringLiteral("background:%1; border-radius:12px;").arg(Paleta::NaranjaSuave));
        ic->setPixmap(Iconos::pixmap(icono, Paleta::color(Paleta::Rojo), 22));
        cabecera->addWidget(ic, 0, Qt::AlignTop);
    }
    auto *textos = new QVBoxLayout;
    textos->setSpacing(3);
    auto *t = crearEtiqueta(titulo, "seccion", this);
    t->setStyleSheet(QStringLiteral("font-size:19px;"));
    t->setWordWrap(true);
    textos->addWidget(t);
    if (!subtitulo.isEmpty()) {
        auto *s = crearEtiqueta(subtitulo, "tenue", this);
        s->setWordWrap(true);
        textos->addWidget(s);
    }
    cabecera->addLayout(textos, 1);
    col->addLayout(cabecera);

    m_cuerpo = new QVBoxLayout;
    m_cuerpo->setSpacing(12);
    col->addLayout(m_cuerpo, 1);

    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);

    m_botones = new QHBoxLayout;
    m_botones->setSpacing(10);
    m_botones->addStretch(1);
    col->addLayout(m_botones);
}

QPushButton *DialogoBase::agregarBoton(const QString &texto, TipoBoton tipo, const QString &icono)
{
    auto *b = crearBoton(texto, tipo, icono, this);
    b->setAutoDefault(false);
    if (tipo == TipoBoton::Primario) b->setDefault(true);
    m_botones->addWidget(b);
    return b;
}

bool Dialogos::confirmar(QWidget *padre, const QString &titulo, const QString &mensaje,
                         const QString &textoAceptar, bool peligro)
{
    DialogoBase d(titulo, QString(), padre, peligro ? QStringLiteral("alerta") : QStringLiteral("info"));
    auto *texto = crearEtiqueta(mensaje, QString(), &d);
    texto->setWordWrap(true);
    texto->setMinimumWidth(380);
    d.cuerpo()->addWidget(texto);
    auto *cancelar = d.agregarBoton(QStringLiteral("Cancelar"));
    auto *aceptar = d.agregarBoton(textoAceptar, TipoBoton::Primario);
    QObject::connect(cancelar, &QPushButton::clicked, &d, &QDialog::reject);
    QObject::connect(aceptar, &QPushButton::clicked, &d, &QDialog::accept);
    // En acciones destructivas el foco inicial queda en Cancelar.
    (peligro ? cancelar : aceptar)->setFocus();
    return d.exec() == QDialog::Accepted;
}

void Dialogos::informar(QWidget *padre, const QString &titulo, const QString &mensaje, AvisoEnLinea::Tipo tipo)
{
    const QString icono = tipo == AvisoEnLinea::Error ? QStringLiteral("alerta")
                        : tipo == AvisoEnLinea::Exito ? QStringLiteral("check") : QStringLiteral("info");
    DialogoBase d(titulo, QString(), padre, icono);
    auto *texto = crearEtiqueta(mensaje, QString(), &d);
    texto->setWordWrap(true);
    texto->setMinimumWidth(360);
    d.cuerpo()->addWidget(texto);
    auto *ok = d.agregarBoton(QStringLiteral("Entendido"), TipoBoton::Primario);
    QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
    d.exec();
}
