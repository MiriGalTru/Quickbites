#include "MarcoAplicacion.h"
#include "Componentes.h"
#include "LogoQuickBites.h"
#include "Iconos.h"
#include "Tema.h"
#include "Configuracion.h"
#include <QBoxLayout>
#include <QButtonGroup>
#include <QKeySequence>
#include <QShortcut>
#include <QStackedWidget>

MarcoAplicacion::MarcoAplicacion(const QString &modulo, QWidget *padre) : QWidget(padre)
{
    setObjectName("fondo");
    setFocusPolicy(Qt::StrongFocus);   // recibe el foco al iniciar sesión, sin resaltar un botón
    auto *fila = new QHBoxLayout(this);
    fila->setContentsMargins(0, 0, 0, 0);
    fila->setSpacing(0);

    // ---------------- Barra lateral
    auto *barra = new QFrame(this);
    barra->setObjectName("barraLateral");
    barra->setFixedWidth(248);
    auto *b = new QVBoxLayout(barra);
    b->setContentsMargins(16, 22, 16, 18);
    b->setSpacing(6);
    auto *marca = new QHBoxLayout;
    marca->setSpacing(10);
    marca->addWidget(new LogoQuickBites(40, barra));
    auto *textos = new QVBoxLayout;
    textos->setSpacing(0);
    textos->addWidget(LogoQuickBites::marcaTexto(15, true, barra));
    textos->addWidget(crearEtiqueta(modulo, "tenueBarra", barra));
    marca->addLayout(textos, 1);
    b->addLayout(marca);
    b->addSpacing(18);
    auto *eyebrow = crearEtiqueta(QStringLiteral("MENÚ"), "tenueBarra", barra);
    eyebrow->setStyleSheet(QStringLiteral("font-weight:800; letter-spacing:1px; font-size:11px; padding-left:6px;"));
    b->addWidget(eyebrow);
    b->addSpacing(2);
    m_menu = new QVBoxLayout;
    m_menu->setSpacing(4);
    b->addLayout(m_menu);
    b->addStretch(1);

    auto *sep = new QFrame(barra);
    sep->setObjectName("separadorBarra");
    b->addWidget(sep);
    b->addSpacing(8);
    auto *usuario = new QHBoxLayout;
    usuario->setSpacing(10);
    m_avatar = new QLabel(barra);
    m_avatar->setObjectName("avatar");
    m_avatar->setFixedSize(38, 38);
    m_avatar->setAlignment(Qt::AlignCenter);
    usuario->addWidget(m_avatar);
    auto *datos = new QVBoxLayout;
    datos->setSpacing(0);
    m_nombre = crearEtiqueta(QString(), QString(), barra);
    m_nombre->setStyleSheet(QStringLiteral("font-weight:700;"));
    m_rol = crearEtiqueta(QString(), "tenueBarra", barra);
    datos->addWidget(m_nombre);
    datos->addWidget(m_rol);
    usuario->addLayout(datos, 1);
    b->addLayout(usuario);
    b->addSpacing(8);
    auto *salir = new QPushButton(QStringLiteral("Cerrar sesión"), barra);
    salir->setObjectName("salirBarra");
    salir->setIcon(Iconos::icono(QStringLiteral("salir"), Paleta::color(Paleta::BarraTexto2)));
    salir->setIconSize(QSize(18, 18));
    salir->setCursor(Qt::PointingHandCursor);
    salir->setToolTip(QStringLiteral("Cerrar sesión y volver a la pantalla de acceso"));
    b->addWidget(salir);
    connect(salir, &QPushButton::clicked, this, &MarcoAplicacion::cerrarSesionSolicitado);
    fila->addWidget(barra);

    // ---------------- Contenido
    auto *derecha = new QVBoxLayout;
    derecha->setContentsMargins(0, 0, 0, 0);
    derecha->setSpacing(0);
    if (Config::VISTA_PREVIA) {
        auto *banner = new QFrame(this);
        banner->setObjectName("bannerVistaPrevia");
        auto *fb = new QHBoxLayout(banner);
        fb->setContentsMargins(20, 7, 20, 7);
        fb->setSpacing(8);
        fb->addWidget(crearIcono(QStringLiteral("info"), QColor(0x6B, 0x4A, 0x00), 16, banner));
        fb->addWidget(crearEtiqueta(QStringLiteral("Vista previa del diseño: la información mostrada es de ejemplo "
                                                   "y todavía no se guarda en la base de datos."), QString(), banner), 1);
        derecha->addWidget(banner);
    }
    m_paginas = new QStackedWidget(this);
    derecha->addWidget(m_paginas, 1);
    fila->addLayout(derecha, 1);

    m_grupo = new QButtonGroup(this);
    m_grupo->setExclusive(true);
    connect(m_grupo, &QButtonGroup::idClicked, this, &MarcoAplicacion::irA);
}

int MarcoAplicacion::agregarSeccion(const QString &icono, const QString &texto, QWidget *pagina)
{
    const int indice = m_botones.size();
    auto *boton = new QPushButton(texto, this);
    boton->setObjectName("navegacion");
    boton->setCheckable(true);
    boton->setCursor(Qt::PointingHandCursor);
    boton->setIcon(Iconos::icono(icono, Paleta::color(Paleta::BarraTexto2), Qt::white));
    boton->setIconSize(QSize(20, 20));
    boton->setMinimumHeight(44);
    const QString atajo = QStringLiteral("Ctrl+%1").arg(indice + 1);
    boton->setToolTip(QStringLiteral("%1 (%2)").arg(texto, atajo));
    boton->setAccessibleName(texto);
    auto *insignia = new QLabel(boton);
    insignia->setObjectName("insignia");
    insignia->setFixedHeight(20);
    insignia->setAlignment(Qt::AlignCenter);
    insignia->setVisible(false);
    auto *interno = new QHBoxLayout(boton);
    interno->setContentsMargins(0, 0, 12, 0);
    interno->addStretch(1);
    interno->addWidget(insignia);
    // Número de la opción (menú numerado, RF-05): equivale al atajo Ctrl+número.
    auto *numero = new QLabel(QString::number(indice + 1), boton);
    numero->setFixedWidth(16);
    numero->setAlignment(Qt::AlignCenter);
    numero->setAttribute(Qt::WA_TransparentForMouseEvents);
    const auto colorNumero = [numero](bool activo) {
        numero->setStyleSheet(QStringLiteral("color:%1; font-size:12px; font-weight:700;").arg(activo ? QStringLiteral("#FFE3CC") : QString::fromLatin1(Paleta::BarraTexto2)));
    };
    colorNumero(false);
    connect(boton, &QPushButton::toggled, numero, colorNumero);
    interno->addSpacing(6);
    interno->addWidget(numero);
    m_menu->addWidget(boton);
    m_grupo->addButton(boton, indice);
    m_botones << boton;
    m_insignias << insignia;

    auto *contenedor = new QWidget(this);
    contenedor->setObjectName("pagina");
    auto *c = new QVBoxLayout(contenedor);
    c->setContentsMargins(30, 26, 30, 24);
    c->addWidget(pagina);
    m_paginas->addWidget(contenedor);

    auto *corto = new QShortcut(QKeySequence(atajo), this);
    connect(corto, &QShortcut::activated, this, [this, indice] { irA(indice); });
    if (indice == 0) irA(0);
    return indice;
}

void MarcoAplicacion::irA(int indice)
{
    if (indice < 0 || indice >= m_botones.size()) return;
    // El estado activo deriva de la página actual: nunca quedan dos opciones encendidas.
    m_botones[indice]->setChecked(true);
    const bool cambio = m_paginas->currentIndex() != indice;
    m_paginas->setCurrentIndex(indice);
    if (cambio || indice == 0) emit seccionCambiada(indice);
}

int MarcoAplicacion::actual() const { return m_paginas->currentIndex(); }

QWidget *MarcoAplicacion::pagina(int indice) const
{
    QWidget *contenedor = m_paginas->widget(indice);
    return contenedor ? contenedor->layout()->itemAt(0)->widget() : nullptr;
}

void MarcoAplicacion::setUsuario(const QString &nombre, const QString &rol)
{
    const QStringList partes = nombre.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    QString iniciales;
    for (int i = 0; i < partes.size() && iniciales.size() < 2; ++i) iniciales += partes[i].left(1).toUpper();
    m_avatar->setText(iniciales);
    m_avatar->setAccessibleName(QStringLiteral("Usuario: ") + nombre);
    m_nombre->setText(m_nombre->fontMetrics().elidedText(nombre, Qt::ElideRight, 150));
    m_nombre->setToolTip(nombre);
    m_rol->setText(rol);
}

void MarcoAplicacion::setInsignia(int indice, int valor)
{
    if (indice < 0 || indice >= m_insignias.size()) return;
    QLabel *insignia = m_insignias[indice];
    insignia->setText(valor > 99 ? QStringLiteral("99+") : QString::number(valor));
    insignia->setMinimumWidth(20);
    insignia->setVisible(valor > 0);
    m_botones[indice]->setAccessibleDescription(valor > 0 ? QStringLiteral("%1 pendientes").arg(valor) : QString());
}
