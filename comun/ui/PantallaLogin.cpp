#include "PantallaLogin.h"
#include "LogoQuickBites.h"
#include "Iconos.h"
#include "Tema.h"
#include "logica/Validador.h"
#include "Configuracion.h"
#include <QAction>
#include <QBoxLayout>
#include <QLineEdit>
#include <QPainter>

namespace {

// Panel de marca con degradado rojo → naranja y círculos amarillos translúcidos.
class PanelMarca : public QWidget
{
public:
    explicit PanelMarca(QWidget *padre) : QWidget(padre) {}
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QLinearGradient g(rect().topLeft(), rect().bottomRight());
        g.setColorAt(0.0, Paleta::color(Paleta::RojoOscuro));
        g.setColorAt(0.55, Paleta::color(Paleta::Rojo));
        g.setColorAt(1.0, Paleta::color(Paleta::Naranja));
        p.fillRect(rect(), g);
        QColor amarillo = Paleta::color(Paleta::Amarillo);
        amarillo.setAlpha(46);
        p.setPen(Qt::NoPen);
        p.setBrush(amarillo);
        p.drawEllipse(QPointF(width() * 0.92, height() * 0.10), width() * 0.30, width() * 0.30);
        amarillo.setAlpha(30);
        p.setBrush(amarillo);
        p.drawEllipse(QPointF(width() * 0.05, height() * 0.98), width() * 0.42, width() * 0.42);
        QColor blanco(255, 255, 255, 22);
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(blanco, 2));
        p.drawEllipse(QPointF(width() * 0.80, height() * 0.78), width() * 0.16, width() * 0.16);
    }
};

}

PantallaLogin::PantallaLogin(const TextosAcceso &textos, QWidget *padre) : QWidget(padre)
{
    setObjectName("fondo");
    auto *fila = new QHBoxLayout(this);
    fila->setContentsMargins(0, 0, 0, 0);
    fila->setSpacing(0);

    // ---------------- Panel de marca
    auto *marca = new PanelMarca(this);
    marca->setMinimumWidth(380);
    auto *m = new QVBoxLayout(marca);
    m->setContentsMargins(48, 44, 48, 40);
    m->setSpacing(0);
    auto *cab = new QHBoxLayout;
    cab->setSpacing(12);
    cab->addWidget(new LogoQuickBites(52, marca));
    cab->addWidget(LogoQuickBites::marcaTexto(22, true, marca));
    cab->addStretch(1);
    m->addLayout(cab);
    m->addStretch(2);
    auto *chip = crearEtiqueta(textos.modulo.toUpper(), QString(), marca);
    chip->setStyleSheet(QStringLiteral("background:rgba(255,255,255,0.16); color:#FFFFFF; border-radius:12px;"
                                       "padding:5px 12px; font-size:11px; font-weight:800; letter-spacing:1px;"));
    m->addWidget(chip, 0, Qt::AlignLeft);
    m->addSpacing(16);
    auto *titular = crearEtiqueta(textos.titular, QString(), marca);
    titular->setWordWrap(true);
    titular->setStyleSheet(QStringLiteral("color:#FFFFFF; font-size:34px; font-weight:800;"));
    m->addWidget(titular);
    m->addSpacing(12);
    auto *desc = crearEtiqueta(textos.descripcion, QString(), marca);
    desc->setWordWrap(true);
    desc->setStyleSheet(QStringLiteral("color:#FFE7D6; font-size:15px;"));
    m->addWidget(desc);
    m->addSpacing(28);
    for (int i = 0; i < textos.puntos.size(); ++i) {
        auto *punto = new QHBoxLayout;
        punto->setSpacing(12);
        auto *ic = new QLabel(marca);
        ic->setFixedSize(34, 34);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet(QStringLiteral("background:rgba(255,255,255,0.16); border-radius:10px;"));
        ic->setPixmap(Iconos::pixmap(textos.iconos.value(i, QStringLiteral("check")), Paleta::color(Paleta::AmarilloSuave), 18));
        punto->addWidget(ic);
        auto *t = crearEtiqueta(textos.puntos[i], QString(), marca);
        t->setWordWrap(true);
        t->setStyleSheet(QStringLiteral("color:#FFFFFF; font-size:14px; font-weight:600;"));
        punto->addWidget(t, 1);
        m->addLayout(punto);
        m->addSpacing(10);
    }
    m->addStretch(3);
    auto *pie = crearEtiqueta(QStringLiteral("QuickBites · Pedidos de comida rápida"), QString(), marca);
    pie->setStyleSheet(QStringLiteral("color:rgba(255,255,255,0.7); font-size:12px;"));
    m->addWidget(pie);
    fila->addWidget(marca, 9);

    // ---------------- Formulario
    auto *zona = new QWidget(this);
    auto *z = new QVBoxLayout(zona);
    z->setContentsMargins(32, 32, 32, 32);
    z->addStretch(1);
    auto *tarjeta = new Tarjeta(zona, 34, 14);
    tarjeta->setMaximumWidth(440);
    tarjeta->setMinimumWidth(360);
    auto *c = tarjeta->contenido();
    auto *cambiar = crearBoton(QStringLiteral("Cambiar de módulo"), TipoBoton::Enlace, QStringLiteral("regresar"), tarjeta);
    cambiar->setToolTip(QStringLiteral("Volver a elegir entre Cliente, Administración/Cocina y Repartidor"));
    c->addWidget(cambiar, 0, Qt::AlignLeft);
    connect(cambiar, &QPushButton::clicked, this, &PantallaLogin::cambioDeModuloSolicitado);
    c->addSpacing(4);
    c->addWidget(crearEtiqueta(QStringLiteral("INICIAR SESIÓN · ") + textos.modulo.toUpper(), "eyebrow", tarjeta));
    auto *titulo = crearEtiqueta(QStringLiteral("¡Hola de nuevo!"), "tituloPagina", tarjeta);
    c->addWidget(titulo);
    auto *sub = crearEtiqueta(QStringLiteral("Entra con tu correo electrónico y contraseña."), "tenue", tarjeta);
    sub->setWordWrap(true);
    c->addWidget(sub);
    c->addSpacing(6);

    m_correo = new QLineEdit(tarjeta);
    m_correo->setPlaceholderText(QStringLiteral("nombre@correo.com"));
    m_correo->setMaxLength(Validador::CORREO_MAX);
    m_correo->addAction(Iconos::icono(QStringLiteral("correo"), Paleta::color(Paleta::Texto3)), QLineEdit::LeadingPosition);
    c->addWidget(new FilaCampo(QStringLiteral("Correo electrónico"), m_correo, QString(), tarjeta));

    m_contrasena = new CampoContrasena(tarjeta);
    m_contrasena->setPlaceholderText(QStringLiteral("Tu contraseña"));
    m_contrasena->addAction(Iconos::icono(QStringLiteral("candado"), Paleta::color(Paleta::Texto3)), QLineEdit::LeadingPosition);
    c->addWidget(new FilaCampo(QStringLiteral("Contraseña"), m_contrasena, QString(), tarjeta));

    m_aviso = new AvisoEnLinea(tarjeta);
    c->addWidget(m_aviso);

    m_entrar = crearBoton(QStringLiteral("Entrar"), TipoBoton::Primario, QStringLiteral("avanzar"), tarjeta);
    m_entrar->setLayoutDirection(Qt::RightToLeft);
    m_entrar->setMinimumHeight(44);
    c->addSpacing(4);
    c->addWidget(m_entrar);

    if (textos.permiteRegistro) {
        auto *registro = new QHBoxLayout;
        registro->addStretch(1);
        registro->addWidget(crearEtiqueta(QStringLiteral("¿Aún no tienes cuenta?"), "tenue", tarjeta));
        auto *crear = crearBoton(QStringLiteral("Crear cuenta"), TipoBoton::Enlace, QString(), tarjeta);
        registro->addWidget(crear);
        registro->addStretch(1);
        c->addSpacing(4);
        c->addLayout(registro);
        connect(crear, &QPushButton::clicked, this, &PantallaLogin::registroSolicitado);
    } else {
        auto *nota = crearEtiqueta(QStringLiteral("Las cuentas del personal las crea Administración."), "muyTenue", tarjeta);
        nota->setAlignment(Qt::AlignCenter);
        nota->setWordWrap(true);
        c->addWidget(nota);
    }

    z->addWidget(tarjeta, 0, Qt::AlignHCenter);
    z->addStretch(1);
    fila->addWidget(zona, 10);

    // Enter en cualquiera de los dos campos equivale a pulsar Entrar.
    connect(m_entrar, &QPushButton::clicked, this, &PantallaLogin::intentarEntrar);
    connect(m_correo, &QLineEdit::returnPressed, this, &PantallaLogin::intentarEntrar);
    connect(m_contrasena, &QLineEdit::returnPressed, this, &PantallaLogin::intentarEntrar);
    connect(m_correo, &QLineEdit::textEdited, this, [this] { if (!m_bloqueadoHasta.isValid()) m_aviso->ocultar(); });
    connect(m_contrasena, &QLineEdit::textEdited, this, [this] { if (!m_bloqueadoHasta.isValid()) m_aviso->ocultar(); });

    m_cuentaRegresiva.setInterval(1000);
    connect(&m_cuentaRegresiva, &QTimer::timeout, this, &PantallaLogin::actualizarBloqueo);
}

void PantallaLogin::intentarEntrar()
{
    if (m_ocupado || m_bloqueadoHasta.isValid()) return;
    const QString correo = Validador::normalizarCorreo(m_correo->text());
    if (correo.isEmpty() || m_contrasena->text().isEmpty()) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Todos los campos son obligatorios."));
        (correo.isEmpty() ? static_cast<QWidget *>(m_correo) : m_contrasena)->setFocus();
        return;
    }
    if (!Validador::correo(correo).isEmpty()) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Escribe un correo con formato válido."));
        m_correo->setFocus();
        return;
    }
    m_aviso->ocultar();
    emit accesoSolicitado(correo, m_contrasena->text());
}

void PantallaLogin::reiniciar()
{
    m_contrasena->clear();
    m_aviso->ocultar();
    setOcupado(false);
    m_correo->setFocus();
}

void PantallaLogin::mostrarAviso(AvisoEnLinea::Tipo tipo, const QString &texto)
{
    m_aviso->mostrar(tipo, texto);
}

void PantallaLogin::setCorreo(const QString &correo)
{
    m_correo->setText(correo);
    m_contrasena->setFocus();
}

void PantallaLogin::setOcupado(bool ocupado)
{
    m_ocupado = ocupado;
    m_entrar->setEnabled(!ocupado && !m_bloqueadoHasta.isValid());
    m_entrar->setText(ocupado ? QStringLiteral("Verificando…") : QStringLiteral("Entrar"));
}

void PantallaLogin::setBloqueadoHasta(const QDateTime &hasta)
{
    m_bloqueadoHasta = hasta;
    m_contrasena->clear();
    actualizarBloqueo();
    if (m_bloqueadoHasta.isValid()) m_cuentaRegresiva.start();
}

void PantallaLogin::actualizarBloqueo()
{
    if (!m_bloqueadoHasta.isValid()) return;
    const qint64 restantes = QDateTime::currentDateTime().secsTo(m_bloqueadoHasta);
    if (restantes <= 0) {
        m_bloqueadoHasta = QDateTime();
        m_cuentaRegresiva.stop();
        m_aviso->mostrar(AvisoEnLinea::Info, QStringLiteral("Ya puedes intentarlo de nuevo."));
        setOcupado(false);
        return;
    }
    m_aviso->mostrar(AvisoEnLinea::Alerta,
                     QStringLiteral("Acceso bloqueado temporalmente por %1 intentos fallidos. "
                                    "Podrás intentarlo de nuevo en %2:%3.")
                         .arg(Config::INTENTOS_LOGIN).arg(restantes / 60).arg(restantes % 60, 2, 10, QLatin1Char('0')));
    m_entrar->setEnabled(false);
}
