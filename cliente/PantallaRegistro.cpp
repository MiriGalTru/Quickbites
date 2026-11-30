#include "PantallaRegistro.h"
#include "ui/CamposCuenta.h"
#include "ui/Componentes.h"
#include "ui/LogoQuickBites.h"
#include "ui/Tema.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QLineEdit>
#include <QScrollArea>

namespace {
QWidget *seccion(const QString &numero, const QString &titulo, const QString &ayuda, QWidget *campos, QWidget *padre)
{
    auto *w = new QWidget(padre);
    auto *col = new QVBoxLayout(w);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(10);
    auto *cab = new QHBoxLayout;
    cab->setSpacing(10);
    auto *n = crearEtiqueta(numero, QString(), w);
    n->setFixedSize(26, 26);
    n->setAlignment(Qt::AlignCenter);
    n->setStyleSheet(QStringLiteral("background:%1; color:%2; border-radius:13px; font-weight:800;")
                         .arg(Paleta::NaranjaSuave, Paleta::RojoOscuro));
    cab->addWidget(n);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(0);
    textos->addWidget(crearEtiqueta(titulo, "seccion", w));
    if (!ayuda.isEmpty()) textos->addWidget(crearEtiqueta(ayuda, "muyTenue", w));
    cab->addLayout(textos, 1);
    col->addLayout(cab);
    col->addWidget(campos);
    return w;
}
}

PantallaRegistro::PantallaRegistro(QWidget *padre) : QWidget(padre)
{
    setObjectName("fondo");
    auto *raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);

    auto *lienzo = new QWidget;
    auto *centro = new QVBoxLayout(lienzo);
    centro->setContentsMargins(32, 28, 32, 28);
    auto *tarjeta = new Tarjeta(lienzo, 34, 22);
    tarjeta->setMaximumWidth(860);
    auto *c = tarjeta->contenido();

    auto *cab = new QHBoxLayout;
    cab->setSpacing(14);
    cab->addWidget(new LogoQuickBites(48, tarjeta));
    auto *textos = new QVBoxLayout;
    textos->setSpacing(2);
    textos->addWidget(crearEtiqueta(QStringLiteral("NUEVA CUENTA DE CLIENTE"), "eyebrow", tarjeta));
    textos->addWidget(crearEtiqueta(QStringLiteral("Crea tu cuenta"), "tituloPagina", tarjeta));
    auto *sub = crearEtiqueta(QStringLiteral("Todos los campos son obligatorios, salvo las referencias de tu dirección."), "tenue", tarjeta);
    sub->setWordWrap(true);
    textos->addWidget(sub);
    cab->addLayout(textos, 1);
    c->addLayout(cab);
    c->addWidget(crearSeparador(tarjeta));

    m_contacto = new CamposContacto;
    m_direccion = new CamposDireccion;
    m_contrasena = new CamposNuevaContrasena(false);
    c->addWidget(seccion(QStringLiteral("1"), QStringLiteral("Tus datos"), QStringLiteral("Con tu correo iniciarás sesión."), m_contacto, tarjeta));
    c->addWidget(seccion(QStringLiteral("2"), QStringLiteral("Dirección de entrega"),
                         QStringLiteral("La usaremos por defecto en tus pedidos a domicilio; podrás cambiarla en cada pedido."), m_direccion, tarjeta));
    c->addWidget(seccion(QStringLiteral("3"), QStringLiteral("Contraseña"), QStringLiteral("Escríbela dos veces para confirmarla."), m_contrasena, tarjeta));

    m_aviso = new AvisoEnLinea(tarjeta);
    c->addWidget(m_aviso);
    auto *botones = new QHBoxLayout;
    auto *volver = crearBoton(QStringLiteral("Ya tengo cuenta"), TipoBoton::Fantasma, QStringLiteral("regresar"), tarjeta);
    m_crear = crearBoton(QStringLiteral("Crear cuenta"), TipoBoton::Primario, QStringLiteral("check"), tarjeta);
    m_crear->setMinimumHeight(42);
    botones->addWidget(volver);
    botones->addStretch(1);
    botones->addWidget(m_crear);
    c->addLayout(botones);

    // Márgenes elásticos en lugar de alineación: la tarjeta recibe la altura real de su contenido.
    auto *horizontal = new QHBoxLayout;
    horizontal->addStretch(1);
    horizontal->addWidget(tarjeta, 100);
    horizontal->addStretch(1);
    centro->addLayout(horizontal);
    centro->addStretch(1);
    raiz->addWidget(envolverEnScroll(lienzo, this));

    connect(volver, &QPushButton::clicked, this, &PantallaRegistro::cancelado);
    connect(m_crear, &QPushButton::clicked, this, &PantallaRegistro::crearCuenta);
    connect(m_contrasena->campoNueva(), &QLineEdit::returnPressed, this, &PantallaRegistro::crearCuenta);
}

void PantallaRegistro::reiniciar()
{
    m_contacto->setValores(QString(), QString(), QString());
    m_direccion->setDireccion(Direccion());
    m_contrasena->limpiar();
    m_aviso->ocultar();
    m_crear->setEnabled(true);
    m_contacto->campoNombre()->setFocus();
}

void PantallaRegistro::crearCuenta()
{
    if (!m_crear->isEnabled()) return;
    // Se validan los tres grupos para mostrar todos los errores a la vez.
    const bool claveOk = m_contrasena->validar();
    const bool direccionOk = m_direccion->validar();
    const bool contactoOk = m_contacto->validar();
    if (!contactoOk || !direccionOk || !claveOk) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Revisa los campos marcados en rojo."));
        return;
    }
    // Vista previa: el correo de la cuenta de ejemplo simula un correo ya registrado.
    if (m_contacto->correo() == DatosDemo::instancia().cliente().correo) {
        m_contacto->setErrorCorreo(QStringLiteral("Ya existe una cuenta con este correo."));
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Ese correo ya está registrado. Inicia sesión o usa otro correo."));
        return;
    }
    m_crear->setEnabled(false);
    m_aviso->ocultar();
    emit cuentaCreada(m_contacto->correo());
}
