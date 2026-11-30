#include "ModuloRepartidor.h"
#include "PantallaEntregas.h"
#include "ui/PantallaLogin.h"
#include "ui/MarcoAplicacion.h"
#include "ui/MonitorInactividad.h"
#include "ui/LogoQuickBites.h"
#include "demo/DatosDemo.h"
#include "Configuracion.h"
#include <QStackedWidget>
#include <QVBoxLayout>

ModuloRepartidor::ModuloRepartidor(QWidget *padre) : QWidget(padre)
{
    m_inactividad = new MonitorInactividad(Config::MINUTOS_INACTIVIDAD, this);
    m_raiz = new QStackedWidget(this);
    auto *capa = new QVBoxLayout(this);
    capa->setContentsMargins(0, 0, 0, 0);
    capa->addWidget(m_raiz);

    TextosAcceso textos;
    textos.modulo = QStringLiteral("Repartidor");
    textos.titular = QStringLiteral("Cada entrega, en el momento justo.");
    textos.descripcion = QStringLiteral("Consulta tus pedidos asignados, la dirección del cliente y el monto a cobrar.");
    textos.puntos = {QStringLiteral("Solo ves los pedidos que te asignaron"),
                     QStringLiteral("Dirección, teléfono y referencias a la mano"),
                     QStringLiteral("Confirmación del cobro en efectivo")};
    textos.iconos = {QStringLiteral("moto"), QStringLiteral("ubicacion"), QStringLiteral("efectivo")};
    m_login = new PantallaLogin(textos, m_raiz);
    m_marco = new MarcoAplicacion(QStringLiteral("Repartidor"), m_raiz);
    m_entregas = new PantallaEntregas;
    m_historial = new PantallaHistorialEntregas;
    m_marco->agregarSeccion(QStringLiteral("moto"), QStringLiteral("Mis entregas"), m_entregas);
    m_marco->agregarSeccion(QStringLiteral("historial"), QStringLiteral("Historial"), m_historial);
    m_raiz->addWidget(m_login);
    m_raiz->addWidget(m_marco);

    connect(m_login, &PantallaLogin::accesoSolicitado, this, [this](const QString &, const QString &) { entrarVistaPrevia(); });
    connect(m_marco, &MarcoAplicacion::cerrarSesionSolicitado, this, [this] { cerrarSesion(false); });
    connect(m_inactividad, &MonitorInactividad::inactivo, this, [this] { cerrarSesion(true); });
    connect(m_entregas, &PantallaEntregas::activosCambiados, this, [this](int n) { m_marco->setInsignia(0, n); });
    connect(m_marco, &MarcoAplicacion::seccionCambiada, this, [this](int i) {
        if (i == 0) m_entregas->recargar(); else m_historial->recargar();
    });
    connect(m_login, &PantallaLogin::cambioDeModuloSolicitado, this, &ModuloRepartidor::volverAlInicio);
    m_login->reiniciar();
    m_raiz->setCurrentWidget(m_login);
}

void ModuloRepartidor::entrarVistaPrevia()
{
    // Vista previa: entra con el primer repartidor activo de ejemplo.
    iniciarSesion(DatosDemo::instancia().repartidoresActivos().first());
}

void ModuloRepartidor::iniciarSesion(const UsuarioVista &usuario)
{
    m_marco->setUsuario(usuario.nombre, textoRol(usuario.rol));
    m_entregas->setRepartidor(usuario.nombre);
    m_historial->setRepartidor(usuario.nombre);
    m_marco->irA(0);
    m_entregas->recargar();
    m_raiz->setCurrentWidget(m_marco);
    m_marco->setFocus();
    m_inactividad->iniciar();
}

void ModuloRepartidor::cerrarSesion(bool porInactividad)
{
    m_inactividad->detener();
    m_login->reiniciar();
    m_raiz->setCurrentWidget(m_login);
    if (porInactividad)
        m_login->mostrarAviso(AvisoEnLinea::Info, QStringLiteral("Tu sesión se cerró tras %1 minutos sin actividad.").arg(Config::MINUTOS_INACTIVIDAD));
}

void ModuloRepartidor::mostrarLogin()
{
    m_login->reiniciar();
    m_raiz->setCurrentWidget(m_login);
}
