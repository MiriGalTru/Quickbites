#include "ModuloCocina.h"
#include "PantallaPedidosCocina.h"
#include "PantallaCatalogo.h"
#include "PantallaPersonal.h"
#include "PantallaHistorialAdmin.h"
#include "PantallaReportes.h"
#include "ui/PantallaLogin.h"
#include "ui/MarcoAplicacion.h"
#include "ui/MonitorInactividad.h"
#include "ui/LogoQuickBites.h"
#include "demo/DatosDemo.h"
#include "Configuracion.h"
#include <QStackedWidget>
#include <QVBoxLayout>

ModuloCocina::ModuloCocina(QWidget *padre) : QWidget(padre)
{
    m_inactividad = new MonitorInactividad(Config::MINUTOS_INACTIVIDAD, this);
    m_raiz = new QStackedWidget(this);
    auto *capa = new QVBoxLayout(this);
    capa->setContentsMargins(0, 0, 0, 0);
    capa->addWidget(m_raiz);

    TextosAcceso textos;
    textos.modulo = QStringLiteral("Administración/Cocina");
    textos.titular = QStringLiteral("Comandas claras, cocina en orden.");
    textos.descripcion = QStringLiteral("Recibe pedidos al instante, asigna tiempos y repartidores, y mantén el menú al día.");
    textos.puntos = {QStringLiteral("Alerta visual y sonora de cada pedido nuevo"),
                     QStringLiteral("Disponibilidad de platillos y extras en un clic"),
                     QStringLiteral("Historial y reportes del negocio")};
    textos.iconos = {QStringLiteral("pedidos"), QStringLiteral("menu"), QStringLiteral("reportes")};
    m_login = new PantallaLogin(textos, m_raiz);

    m_marco = new MarcoAplicacion(QStringLiteral("Administración/Cocina"), m_raiz);
    m_pedidos = new PantallaPedidosCocina;
    m_catalogo = new PantallaCatalogo;
    m_personal = new PantallaPersonal;
    m_historial = new PantallaHistorialAdmin;
    m_reportes = new PantallaReportes;
    m_marco->agregarSeccion(QStringLiteral("pedidos"), QStringLiteral("Comandas"), m_pedidos);
    m_marco->agregarSeccion(QStringLiteral("catalogo"), QStringLiteral("Catálogo"), m_catalogo);
    m_marco->agregarSeccion(QStringLiteral("personal"), QStringLiteral("Personal"), m_personal);
    m_marco->agregarSeccion(QStringLiteral("historial"), QStringLiteral("Historial"), m_historial);
    m_marco->agregarSeccion(QStringLiteral("reportes"), QStringLiteral("Reportes"), m_reportes);
    m_raiz->addWidget(m_login);
    m_raiz->addWidget(m_marco);

    connect(m_login, &PantallaLogin::accesoSolicitado, this, [this](const QString &, const QString &) {
        // Vista previa: entra con la primera cuenta de Administración/Cocina de ejemplo.
        iniciarSesion(DatosDemo::instancia().personal().first());
    });
    connect(m_marco, &MarcoAplicacion::cerrarSesionSolicitado, this, [this] { cerrarSesion(false); });
    connect(m_inactividad, &MonitorInactividad::inactivo, this, [this] { cerrarSesion(true); });
    connect(m_pedidos, &PantallaPedidosCocina::pendientesCambiados, this, [this](int n) { m_marco->setInsignia(Pedidos, n); });
    connect(m_marco, &MarcoAplicacion::seccionCambiada, this, [this](int i) {
        if (i == Catalogo) m_catalogo->recargar();
        if (i == Personal) m_personal->recargar();
        if (i == Historial) m_historial->recargar();
    });
    connect(m_login, &PantallaLogin::cambioDeModuloSolicitado, this, &ModuloCocina::volverAlInicio);
    m_login->reiniciar();
    m_raiz->setCurrentWidget(m_login);
}

void ModuloCocina::entrarVistaPrevia()
{
    iniciarSesion(DatosDemo::instancia().personal().first());
}

void ModuloCocina::iniciarSesion(const UsuarioVista &usuario)
{
    m_usuario = usuario;
    m_marco->setUsuario(usuario.nombre, textoRol(usuario.rol));
    m_personal->setSesion(usuario.id);
    m_marco->irA(Pedidos);
    m_raiz->setCurrentWidget(m_marco);
    m_marco->setFocus();
    m_pedidos->activarRevision(true);
    m_inactividad->iniciar();
}

void ModuloCocina::cerrarSesion(bool porInactividad)
{
    m_inactividad->detener();
    m_pedidos->activarRevision(false);
    m_usuario = UsuarioVista();
    m_login->reiniciar();
    m_raiz->setCurrentWidget(m_login);
    if (porInactividad)
        m_login->mostrarAviso(AvisoEnLinea::Info, QStringLiteral("Tu sesión se cerró tras %1 minutos sin actividad.").arg(Config::MINUTOS_INACTIVIDAD));
}

void ModuloCocina::seleccionarPedidoEnEstado(EstadoPedido estado)
{
    m_marco->irA(Pedidos);
    m_pedidos->seleccionarEstado(estado);
}

void ModuloCocina::mostrarPestanaCatalogo(int indice)
{
    m_marco->irA(Catalogo);
    m_catalogo->mostrarPestana(indice);
}

void ModuloCocina::mostrarLogin()
{
    m_login->reiniciar();
    m_raiz->setCurrentWidget(m_login);
}
