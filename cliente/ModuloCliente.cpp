#include "ModuloCliente.h"
#include "PantallaRegistro.h"
#include "PantallaMenu.h"
#include "DialogoPlatillo.h"
#include "PantallaCarrito.h"
#include "PantallaCheckout.h"
#include "PantallaRastreo.h"
#include "PantallaHistorialCliente.h"
#include "PantallaMisDatos.h"
#include "ui/PantallaLogin.h"
#include "ui/MarcoAplicacion.h"
#include "ui/MonitorInactividad.h"
#include "ui/Dialogos.h"
#include "ui/VistaTicket.h"
#include "ui/LogoQuickBites.h"
#include "modelo/Carrito.h"
#include "demo/DatosDemo.h"
#include "Configuracion.h"
#include <QStackedWidget>
#include <QVBoxLayout>

ModuloCliente::ModuloCliente(QWidget *padre) : QWidget(padre)
{

    m_carrito = new Carrito(this);
    m_inactividad = new MonitorInactividad(Config::MINUTOS_INACTIVIDAD, this);
    m_raiz = new QStackedWidget(this);
    auto *capa = new QVBoxLayout(this);
    capa->setContentsMargins(0, 0, 0, 0);
    capa->addWidget(m_raiz);

    TextosAcceso textos;
    textos.modulo = QStringLiteral("Cliente");
    textos.titular = QStringLiteral("Tu antojo, rápido y a tiempo.");
    textos.descripcion = QStringLiteral("Pide tus burgers, alitas, bebidas y postres favoritos y sigue tu pedido hasta tu puerta.");
    textos.puntos = {QStringLiteral("Personaliza cada platillo con extras y notas"),
                     QStringLiteral("Paga en efectivo, con tarjeta o por transferencia"),
                     QStringLiteral("Consulta el estado de tu pedido cuando quieras")};
    textos.iconos = {QStringLiteral("menu"), QStringLiteral("tarjeta"), QStringLiteral("rastreo")};
    textos.permiteRegistro = true;
    m_login = new PantallaLogin(textos, m_raiz);
    m_registro = new PantallaRegistro(m_raiz);

    m_marco = new MarcoAplicacion(QStringLiteral("Cliente"), m_raiz);
    m_menu = new PantallaMenu;
    m_compra = new QStackedWidget;
    m_vistaCarrito = new PantallaCarrito(m_carrito);
    m_checkout = new PantallaCheckout(m_carrito);
    m_compra->addWidget(m_vistaCarrito);
    m_compra->addWidget(m_checkout);
    m_rastreo = new PantallaRastreo;
    m_historial = new PantallaHistorialCliente;
    m_misDatos = new PantallaMisDatos;
    m_marco->agregarSeccion(QStringLiteral("menu"), QStringLiteral("Menú"), m_menu);
    m_marco->agregarSeccion(QStringLiteral("carrito"), QStringLiteral("Carrito"), m_compra);
    m_marco->agregarSeccion(QStringLiteral("rastreo"), QStringLiteral("Rastrear pedido"), m_rastreo);
    m_marco->agregarSeccion(QStringLiteral("historial"), QStringLiteral("Historial"), m_historial);
    m_marco->agregarSeccion(QStringLiteral("perfil"), QStringLiteral("Mis datos"), m_misDatos);

    m_raiz->addWidget(m_login);
    m_raiz->addWidget(m_registro);
    m_raiz->addWidget(m_marco);

    // ---------------- Acceso
    connect(m_login, &PantallaLogin::accesoSolicitado, this, [this](const QString &, const QString &) {
        // Vista previa: cualquier credencial con formato válido entra con la cuenta de ejemplo.
        iniciarSesion(DatosDemo::instancia().cliente());
    });
    connect(m_login, &PantallaLogin::registroSolicitado, this, &ModuloCliente::mostrarRegistro);
    connect(m_login, &PantallaLogin::cambioDeModuloSolicitado, this, &ModuloCliente::volverAlInicio);
    connect(m_registro, &PantallaRegistro::cancelado, this, &ModuloCliente::mostrarLogin);
    connect(m_registro, &PantallaRegistro::cuentaCreada, this, [this](const QString &correo) {
        mostrarLogin();
        m_login->setCorreo(correo);
        m_login->mostrarAviso(AvisoEnLinea::Exito, QStringLiteral("Tu cuenta fue creada. Inicia sesión con tu correo y contraseña."));
    });
    connect(m_marco, &MarcoAplicacion::cerrarSesionSolicitado, this, &ModuloCliente::solicitarCierre);
    connect(m_inactividad, &MonitorInactividad::inactivo, this, [this] { cerrarSesion(true); });

    // ---------------- Navegación y compra
    connect(m_marco, &MarcoAplicacion::seccionCambiada, this, [this](int i) {
        if (i == SeccionCarrito) m_compra->setCurrentWidget(m_vistaCarrito);
        if (i == Rastreo) m_rastreo->recargar();
        if (i == Historial) m_historial->recargar();
        if (i == MisDatos) m_misDatos->cargar(m_usuario);
    });
    connect(m_menu, &PantallaMenu::platilloElegido, this, [this](int id) {
        const PlatilloVista *p = DatosDemo::instancia().platillo(id);
        if (!p || !p->disponible) {
            Dialogos::informar(this, QStringLiteral("Producto no disponible"), QStringLiteral("Producto temporalmente agotado."),
                               AvisoEnLinea::Alerta);
            m_menu->recargar();
            return;
        }
        PlatilloVista platillo = *p;
        for (const auto &x : DatosDemo::instancia().platillos(p->categoriaId)) if (x.id == id) platillo = x;
        DialogoPlatillo dialogo(platillo, DatosDemo::instancia().extrasDe(id), this);
        while (dialogo.exec() == QDialog::Accepted) {
            const QString error = m_carrito->agregar(dialogo.linea());
            if (error.isEmpty()) {
                m_menu->mostrarConfirmacion(QStringLiteral("Se agregó «%1» al carrito.").arg(platillo.nombre));
                break;
            }
            dialogo.mostrarError(error);
        }
    });
    connect(m_vistaCarrito, &PantallaCarrito::irAlMenu, this, [this] { m_marco->irA(Menu); });
    connect(m_vistaCarrito, &PantallaCarrito::continuarSolicitado, this, &ModuloCliente::irACheckout);
    connect(m_checkout, &PantallaCheckout::regresar, this, [this] { m_compra->setCurrentWidget(m_vistaCarrito); });
    connect(m_checkout, &PantallaCheckout::compraCancelada, this, [this] {
        m_compra->setCurrentWidget(m_vistaCarrito);
        m_marco->irA(Menu);
    });
    connect(m_checkout, &PantallaCheckout::pedidoConfirmado, this, [this](const PedidoVista &pedido) {
        m_carrito->vaciar();
        m_compra->setCurrentWidget(m_vistaCarrito);
        DialogoTicket ticket(pedido, QStringLiteral("¡Pedido recibido!"), this);
        ticket.exec();
        m_marco->irA(Rastreo);
        actualizarInsignias();
    });
    connect(m_rastreo, &PantallaRastreo::irAlMenu, this, [this] { m_marco->irA(Menu); });
    connect(m_rastreo, &PantallaRastreo::pedidosCambiados, this, &ModuloCliente::actualizarInsignias);
    connect(m_misDatos, &PantallaMisDatos::datosGuardados, this, [this](const UsuarioVista &u) {
        m_usuario = u;
        m_marco->setUsuario(u.nombre, QStringLiteral("Cliente"));
        m_checkout->setCliente(u);
    });
    connect(m_carrito, &Carrito::cambiado, this, &ModuloCliente::actualizarInsignias);

    mostrarLogin();
}

void ModuloCliente::mostrarLogin()
{
    m_login->reiniciar();
    m_raiz->setCurrentWidget(m_login);
}

void ModuloCliente::mostrarRegistro()
{
    m_registro->reiniciar();
    m_raiz->setCurrentWidget(m_registro);
}

void ModuloCliente::entrarVistaPrevia()
{
    iniciarSesion(DatosDemo::instancia().cliente());
}

void ModuloCliente::irACheckout()
{
    if (m_carrito->vacio()) {
        Dialogos::informar(this, QStringLiteral("Carrito vacío"), QStringLiteral("Tu carrito está vacío."), AvisoEnLinea::Alerta);
        return;
    }
    m_marco->irA(SeccionCarrito);
    m_checkout->preparar();
    m_compra->setCurrentWidget(m_checkout);
}

void ModuloCliente::iniciarSesion(const UsuarioVista &usuario)
{
    m_usuario = usuario;
    m_marco->setUsuario(usuario.nombre, QStringLiteral("Cliente"));
    m_checkout->setCliente(usuario);
    m_menu->recargar();
    m_marco->irA(Menu);
    m_raiz->setCurrentWidget(m_marco);
    m_marco->setFocus();
    m_inactividad->iniciar();
    actualizarInsignias();
}

void ModuloCliente::solicitarCierre()
{
    if (!m_carrito->vacio()) {
        const QString mensaje = QStringLiteral("Tienes %1 producto(s) en tu carrito. Si cierras sesión se descartarán.")
                                    .arg(m_carrito->articulos());
        if (!Dialogos::confirmar(this, QStringLiteral("¿Cerrar sesión?"), mensaje, QStringLiteral("Cerrar sesión"), true)) return;
    }
    cerrarSesion(false);
}

void ModuloCliente::cerrarSesion(bool porInactividad)
{
    const bool teniaProductos = !m_carrito->vacio();
    m_inactividad->detener();
    m_carrito->vaciar();
    m_usuario = UsuarioVista();
    m_compra->setCurrentWidget(m_vistaCarrito);
    mostrarLogin();
    if (porInactividad) {
        m_login->mostrarAviso(AvisoEnLinea::Info,
                              QStringLiteral("Tu sesión se cerró tras %1 minutos sin actividad.%2")
                                  .arg(Config::MINUTOS_INACTIVIDAD)
                                  .arg(teniaProductos ? QStringLiteral(" Los productos del carrito se descartaron.") : QString()));
    }
}

void ModuloCliente::actualizarInsignias()
{
    m_marco->setInsignia(SeccionCarrito, m_carrito->articulos());
    int activos = 0;
    for (const auto &p : DatosDemo::instancia().pedidosDelCliente()) if (estadoActivo(p.estado)) ++activos;
    m_marco->setInsignia(Rastreo, activos);
}
