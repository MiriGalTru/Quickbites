// Herramienta de desarrollo: abre cada pantalla real de los tres módulos en
// la ventana única del sistema y guarda una captura PNG para revisión visual.
// Uso: CapturasInterfaz <carpeta_salida> [ancho alto]
#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QTimer>
#include <QThread>
#include "ui/Tema.h"
#include "ui/MarcoAplicacion.h"
#include "ui/VistaTicket.h"
#include "ui/Dialogos.h"
#include "modelo/Carrito.h"
#include "demo/DatosDemo.h"
#include "ModuloCliente.h"
#include "DialogoPlatillo.h"
#include "ModuloCocina.h"
#include "DialogosCocina.h"
#include "DialogosCatalogo.h"
#include "ModuloRepartidor.h"
#include "VentanaPrincipal.h"

static QString g_salida;

static void esperar(int ms = 120)
{
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) { QApplication::processEvents(); QThread::msleep(10); }
}

static void guardar(QWidget *w, const QString &nombre)
{
    esperar();
    w->grab().save(QDir(g_salida).filePath(nombre + QStringLiteral(".png")));
}

static void capturarDialogo(QDialog *d, const QString &nombre)
{
    d->show();
    esperar(200);
    guardar(d, nombre);
    d->close();
    delete d;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Tema::aplicar(app);
    g_salida = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QStringLiteral("capturas");
    const int ancho = argc > 3 ? QString(argv[2]).toInt() : 1280;
    const int alto = argc > 3 ? QString(argv[3]).toInt() : 800;
    const QString sufijo = QStringLiteral("_%1x%2").arg(ancho).arg(alto);
    QDir().mkpath(g_salida);
    auto &datos = DatosDemo::instancia();
    VentanaPrincipal ventana;
    ventana.resize(ancho, alto);
    ventana.show();
    guardar(&ventana, QStringLiteral("i01_inicio") + sufijo);

    // ------------------------------------------------------------ Cliente
    {
        ventana.abrirModulo(Modulo::Cliente);
        ModuloCliente &v = *ventana.cliente();
        guardar(&v, QStringLiteral("c01_login") + sufijo);
        v.mostrarRegistro();
        guardar(&v, QStringLiteral("c02_registro") + sufijo);
        v.entrarVistaPrevia();
        guardar(&v, QStringLiteral("c03_menu") + sufijo);
        auto agregar = [&](int id, int cantidad, QList<int> extras, const QString &notas) {
            const PlatilloVista *p = datos.platillo(id);
            LineaCarrito l;
            l.platilloId = id; l.platillo = p->nombre; l.precioBase = p->precioBase; l.cantidad = cantidad; l.notas = notas;
            l.iconoCategoria = datos.platillos(p->categoriaId).first().iconoCategoria;
            for (int e : extras) l.extras << ExtraElegido{e, datos.extra(e)->nombre, datos.extra(e)->precio};
            v.carrito()->agregar(l);
        };
        agregar(1, 2, {1, 2}, QStringLiteral("Una sin cebolla, por favor"));
        agregar(5, 1, {7}, QString());
        agregar(9, 1, {}, QString());
        v.marco()->irA(ModuloCliente::SeccionCarrito);
        guardar(&v, QStringLiteral("c04_carrito") + sufijo);
        v.irACheckout();
        guardar(&v, QStringLiteral("c05_checkout") + sufijo);
        v.marco()->irA(ModuloCliente::Rastreo);
        guardar(&v, QStringLiteral("c06_rastreo") + sufijo);
        v.marco()->irA(ModuloCliente::Historial);
        guardar(&v, QStringLiteral("c07_historial") + sufijo);
        v.marco()->irA(ModuloCliente::MisDatos);
        guardar(&v, QStringLiteral("c08_misdatos") + sufijo);
        PlatilloVista p = datos.platillos(1).first();
        capturarDialogo(new DialogoPlatillo(p, datos.extrasDe(p.id), &v), QStringLiteral("c09_personalizar"));
        capturarDialogo(new DialogoTicket(datos.pedidosDelCliente().first(), QStringLiteral("Ticket"), &v), QStringLiteral("c10_ticket"));
        v.marco()->irA(ModuloCliente::Menu);
        v.carrito()->vaciar();
    }

    // ------------------------------------------------------------- Cocina
    {
        ventana.abrirModulo(Modulo::Cocina);
        ModuloCocina &v = *ventana.cocina();
        guardar(&v, QStringLiteral("k01_login") + sufijo);
        v.entrarVistaPrevia();
        guardar(&v, QStringLiteral("k02_pedidos") + sufijo);
        v.seleccionarPedidoEnEstado(EstadoPedido::Listo);
        guardar(&v, QStringLiteral("k03_pedidos_listo") + sufijo);
        v.marco()->irA(ModuloCocina::Catalogo);
        guardar(&v, QStringLiteral("k04_catalogo") + sufijo);
        v.mostrarPestanaCatalogo(1);
        guardar(&v, QStringLiteral("k05_categorias") + sufijo);
        v.mostrarPestanaCatalogo(2);
        guardar(&v, QStringLiteral("k06_extras") + sufijo);
        v.marco()->irA(ModuloCocina::Personal);
        guardar(&v, QStringLiteral("k07_personal") + sufijo);
        v.marco()->irA(ModuloCocina::Historial);
        guardar(&v, QStringLiteral("k08_historial") + sufijo);
        v.marco()->irA(ModuloCocina::Reportes);
        guardar(&v, QStringLiteral("k09_reportes") + sufijo);
        capturarDialogo(new DialogoAceptarPedido(datos.pedidos().first(), &v), QStringLiteral("k10_aceptar"));
        capturarDialogo(new DialogoAsignarRepartidor(datos.pedidos()[4], datos.repartidoresActivos(), &v), QStringLiteral("k11_asignar"));
        capturarDialogo(new DialogoCancelarPedido(datos.pedidos().first(), &v), QStringLiteral("k12_cancelar"));
        const PlatilloVista primero = datos.platillos().first();
        capturarDialogo(new DialogoEdicionPlatillo(&primero, &v), QStringLiteral("k13_editar_platillo"));
        capturarDialogo(new DialogoPersonal(&datos.personal()[2], 1, &v), QStringLiteral("k14_editar_personal"));
    }

    // --------------------------------------------------------- Repartidor
    {
        ventana.abrirModulo(Modulo::Repartidor);
        ModuloRepartidor &v = *ventana.repartidor();
        guardar(&v, QStringLiteral("r01_login") + sufijo);
        v.entrarVistaPrevia();
        guardar(&v, QStringLiteral("r02_entregas") + sufijo);
        v.marco()->irA(1);
        guardar(&v, QStringLiteral("r03_historial") + sufijo);
    }
    return 0;
}
