#include "DatosDemo.h"
#include "Configuracion.h"
#include <QRandomGenerator>
#include <algorithm>

DatosDemo &DatosDemo::instancia()
{
    static DatosDemo datos;
    return datos;
}

DatosDemo::DatosDemo()
{
    cargarCatalogo();
    cargarPersonas();
    cargarPedidos();
}

void DatosDemo::cargarCatalogo()
{
    m_categorias = {
        {1, QStringLiteral("Burgers"), QStringLiteral("burger"), true, 0},
        {2, QStringLiteral("Wings"), QStringLiteral("alitas"), true, 0},
        {3, QStringLiteral("Drinks"), QStringLiteral("bebida"), true, 0},
        {4, QStringLiteral("Desserts"), QStringLiteral("postre"), true, 0},
        {5, QStringLiteral("Combos de temporada"), QStringLiteral("categoria"), false, 0},
    };
    m_extras = {
        {1, QStringLiteral("Queso extra"), 1500, true, 0},
        {2, QStringLiteral("Tocino"), 2200, true, 0},
        {3, QStringLiteral("Jalapeños"), 1000, true, 0},
        {4, QStringLiteral("Aguacate"), 2000, true, 0},
        {5, QStringLiteral("Salsa BBQ extra"), 1000, true, 0},
        {6, QStringLiteral("Salsa búfalo extra"), 1000, true, 0},
        {7, QStringLiteral("Aderezo ranch"), 1200, true, 0},
        {8, QStringLiteral("Crema batida"), 1200, true, 0},
        {9, QStringLiteral("Bola de helado"), 2500, true, 0},
        {10, QStringLiteral("Aros de cebolla"), 2800, false, 0},
    };
    auto p = [this](int id, int cat, const QString &n, const QString &d, Centavos precio, bool disp, QList<int> ex) {
        PlatilloVista v;
        v.id = id; v.categoriaId = cat; v.nombre = n; v.descripcion = d; v.precioBase = precio;
        v.disponible = disp; v.extras = ex;
        m_platillos << v;
    };
    p(1, 1, QStringLiteral("Clásica QuickBites"), QStringLiteral("Carne de res de 150 g, queso americano, lechuga, jitomate y salsa de la casa."), 12900, true, {1, 2, 3, 4});
    p(2, 1, QStringLiteral("BBQ Ahumada"), QStringLiteral("Carne de res, queso cheddar, tocino crujiente, cebolla caramelizada y salsa BBQ."), 14900, true, {1, 2, 3, 5, 10});
    p(3, 1, QStringLiteral("Doble Picante"), QStringLiteral("Doble carne, queso pepper jack, jalapeños asados y mayonesa de chipotle."), 16900, false, {1, 2, 3});
    p(4, 1, QStringLiteral("Pollo Crujiente"), QStringLiteral("Pechuga empanizada, lechuga, pepinillos y aderezo ranch en pan brioche."), 13900, true, {1, 3, 4, 7});
    p(5, 2, QStringLiteral("Alitas búfalo (10 pzas)"), QStringLiteral("Alitas bañadas en salsa búfalo clásica, con bastones de apio."), 15900, true, {6, 7});
    p(6, 2, QStringLiteral("Alitas BBQ miel (10 pzas)"), QStringLiteral("Alitas glaseadas con BBQ y miel, ligeramente ahumadas."), 15900, true, {5, 7});
    p(7, 2, QStringLiteral("Boneless mango habanero"), QStringLiteral("250 g de boneless con salsa dulce de mango y un toque de habanero."), 14900, true, {6, 7});
    p(8, 3, QStringLiteral("Limonada natural"), QStringLiteral("500 ml, preparada al momento."), 4500, true, {});
    p(9, 3, QStringLiteral("Malteada de vainilla"), QStringLiteral("400 ml de malteada espesa de vainilla."), 6900, true, {8});
    p(10, 3, QStringLiteral("Refresco de lata"), QStringLiteral("355 ml, sabores disponibles en mostrador."), 3200, true, {});
    p(11, 4, QStringLiteral("Brownie con helado"), QStringLiteral("Brownie tibio de chocolate con una bola de helado de vainilla."), 7900, true, {8, 9});
    p(12, 4, QStringLiteral("Pay de queso"), QStringLiteral("Rebanada de pay horneado con base de galleta."), 6500, true, {8});
    p(13, 4, QStringLiteral("Churros con cajeta (6 pzas)"), QStringLiteral("Churros recién hechos con azúcar y canela, con cajeta para acompañar."), 5500, true, {});
    p(14, 5, QStringLiteral("Combo navideño"), QStringLiteral("Platillo de una categoría inactiva: no se muestra al cliente."), 19900, true, {});
}

void DatosDemo::cargarPersonas()
{
    m_cliente.id = 100;
    m_cliente.rol = Rol::Cliente;
    m_cliente.nombre = QStringLiteral("Ana Sofía Ramírez");
    m_cliente.correo = QStringLiteral("ana.ramirez@correo.com");
    m_cliente.telefono = QStringLiteral("5512345678");
    m_cliente.direccion = {QStringLiteral("Av. Té 950, interior 4"), QStringLiteral("Granjas México"), QStringLiteral("08400"),
                           QStringLiteral("Portón negro, frente a la papelería")};

    auto u = [this](int id, Rol rol, const QString &n, const QString &c, const QString &t, const QString &veh, bool activo, int enCurso) {
        UsuarioVista v;
        v.id = id; v.rol = rol; v.nombre = n; v.correo = c; v.telefono = t; v.vehiculo = veh;
        v.activo = activo; v.pedidosEnCurso = enCurso;
        m_personal << v;
    };
    u(1, Rol::AdministradorCocina, QStringLiteral("Laura Méndez Ortiz"), QStringLiteral("laura.mendez@quickbites.mx"), QStringLiteral("5523456789"), QString(), true, 0);
    u(2, Rol::AdministradorCocina, QStringLiteral("Jorge Salinas Pérez"), QStringLiteral("jorge.salinas@quickbites.mx"), QStringLiteral("5534567890"), QString(), true, 0);
    u(3, Rol::Repartidor, QStringLiteral("Carlos Hernández Ruiz"), QStringLiteral("carlos.hernandez@quickbites.mx"), QStringLiteral("5545678901"), QStringLiteral("Motocicleta roja · placas 12-ABC-3"), true, 2);
    u(4, Rol::Repartidor, QStringLiteral("Daniel Torres Vega"), QStringLiteral("daniel.torres@quickbites.mx"), QStringLiteral("5556789012"), QStringLiteral("Bicicleta eléctrica negra"), true, 0);
    u(5, Rol::Repartidor, QStringLiteral("Rosa Jiménez Cruz"), QStringLiteral("rosa.jimenez@quickbites.mx"), QStringLiteral("5567890123"), QStringLiteral("Motoneta blanca · placas 45-XYZ-6"), false, 0);
}

LineaPedidoVista DatosDemo::linea(int platilloId, int cantidad, const QList<int> &extras, const QString &notas) const
{
    LineaPedidoVista l;
    const PlatilloVista *p = platillo(platilloId);
    l.platillo = p ? p->nombre : QString();
    l.cantidad = cantidad;
    l.notas = notas;
    l.precioUnitario = p ? p->precioBase : 0;
    for (int id : extras) {
        if (const ExtraVista *e = extra(id)) {
            l.extras << ExtraElegido{e->id, e->nombre, e->precio};
            l.precioUnitario += e->precio;
        }
    }
    return l;
}

PedidoVista DatosDemo::crear(EstadoPedido estado, int minutosAtras, Modalidad modalidad, MetodoPago pago,
                             const QString &cliente, const QString &telefono, const QList<LineaPedidoVista> &lineas)
{
    PedidoVista p;
    p.id = m_siguientePedido++;
    p.fechaHora = QDateTime::currentDateTime().addSecs(-60LL * minutosAtras);
    p.folio = nuevoFolio(p.fechaHora);
    p.cliente = cliente;
    p.telefonoCliente = telefono;
    p.modalidad = modalidad;
    p.metodoPago = pago;
    p.estado = estado;
    p.lineas = lineas;
    for (const auto &l : lineas) p.subtotal += l.subtotal();
    p.envio = modalidad == Modalidad::Domicilio ? Config::COSTO_ENVIO_CENTAVOS : 0;
    p.total = p.subtotal + p.envio;
    if (modalidad == Modalidad::Domicilio)
        p.direccion = {QStringLiteral("Calle Oriente 253 No. 118"), QStringLiteral("Agrícola Oriental"), QStringLiteral("08500"), QString()};
    if (estado != EstadoPedido::Recibido && estado != EstadoPedido::Cancelado) {
        p.tiempoEstimadoMin = 25;
        p.aceptadoEn = p.fechaHora.addSecs(120);
    }
    return p;
}

void DatosDemo::cargarPedidos()
{
    const QString mariana = QStringLiteral("Mariana López Reyes");
    const QString luis = QStringLiteral("Luis Alberto Gómez");
    const QString ana = m_cliente.nombre;
    const QString carlos = QStringLiteral("Carlos Hernández Ruiz");
    const QString vehCarlos = QStringLiteral("Motocicleta roja · placas 12-ABC-3");

    m_pedidos << crear(EstadoPedido::Recibido, 2, Modalidad::Domicilio, MetodoPago::Efectivo, mariana, QStringLiteral("5587654321"),
                       {linea(1, 2, {1, 2}, QStringLiteral("Una sin cebolla, por favor")), linea(8, 2)});
    m_pedidos << crear(EstadoPedido::Recibido, 7, Modalidad::ParaLlevar, MetodoPago::Tarjeta, luis, QStringLiteral("5576543210"),
                       {linea(5, 1, {7}), linea(10, 1)});
    m_pedidos << crear(EstadoPedido::EnPreparacion, 12, Modalidad::Domicilio, MetodoPago::Transferencia, ana, m_cliente.telefono,
                       {linea(2, 1, {3}), linea(9, 1, {8}), linea(13, 1)});
    m_pedidos.last().direccion = m_cliente.direccion;
    m_pedidos << crear(EstadoPedido::EnPreparacion, 18, Modalidad::ParaLlevar, MetodoPago::Efectivo, QStringLiteral("Patricia Núñez Soto"), QStringLiteral("5565432109"),
                       {linea(7, 2), linea(11, 1, {9})});
    m_pedidos << crear(EstadoPedido::Listo, 26, Modalidad::Domicilio, MetodoPago::Tarjeta, QStringLiteral("Ricardo Flores Díaz"), QStringLiteral("5554321098"),
                       {linea(4, 1, {4}), linea(12, 1)});
    m_pedidos << crear(EstadoPedido::Listo, 30, Modalidad::ParaLlevar, MetodoPago::Efectivo, QStringLiteral("Sofía Morales Luna"), QStringLiteral("5543210987"),
                       {linea(6, 1), linea(8, 1)});
    m_pedidos << crear(EstadoPedido::Listo, 33, Modalidad::Domicilio, MetodoPago::Efectivo, QStringLiteral("Héctor Castillo Ramos"), QStringLiteral("5532109876"),
                       {linea(1, 1), linea(5, 1, {6, 7})});
    m_pedidos.last().repartidor = carlos;
    m_pedidos.last().vehiculo = vehCarlos;
    m_pedidos << crear(EstadoPedido::EnCamino, 41, Modalidad::Domicilio, MetodoPago::Transferencia, QStringLiteral("Valeria Ortega Cano"), QStringLiteral("5521098765"),
                       {linea(2, 2, {1}), linea(10, 2)});
    m_pedidos.last().repartidor = carlos;
    m_pedidos.last().vehiculo = vehCarlos;

    // Historial: pedidos cerrados de los últimos días.
    QRandomGenerator azar(20261130);
    const QStringList clientes = {mariana, luis, ana, QStringLiteral("Patricia Núñez Soto"), QStringLiteral("Ricardo Flores Díaz"),
                                  QStringLiteral("Sofía Morales Luna"), QStringLiteral("Héctor Castillo Ramos")};
    const QStringList repartidores = {carlos, QStringLiteral("Daniel Torres Vega")};
    const QList<int> horas = {13, 13, 14, 14, 14, 15, 19, 20, 20, 21, 18, 12};
    for (int i = 0; i < 46; ++i) {
        const int dias = 1 + i / 4;
        const int hora = horas[azar.bounded(horas.size())];
        const QDateTime cuando(QDate::currentDate().addDays(-dias), QTime(hora, azar.bounded(60)));
        const int minutos = int(cuando.secsTo(QDateTime::currentDateTime()) / 60);
        QList<LineaPedidoVista> lineas;
        const int n = 1 + azar.bounded(3);
        for (int k = 0; k < n; ++k) {
            int id = 1 + azar.bounded(13);
            if (id == 3) id = 1;
            lineas << linea(id, 1 + azar.bounded(2), azar.bounded(3) == 0 ? QList<int>{1} : QList<int>{});
        }
        const bool cancelado = i % 13 == 7;
        const Modalidad mod = azar.bounded(3) == 0 ? Modalidad::ParaLlevar : Modalidad::Domicilio;
        const QString cliente = clientes[azar.bounded(clientes.size())];
        PedidoVista p = crear(cancelado ? EstadoPedido::Cancelado : EstadoPedido::Entregado, minutos, mod,
                              static_cast<MetodoPago>(azar.bounded(3)), cliente, QStringLiteral("5500000000"), lineas);
        if (cliente == ana) { p.telefonoCliente = m_cliente.telefono; if (mod == Modalidad::Domicilio) p.direccion = m_cliente.direccion; }
        if (cancelado) {
            p.motivoCancelacion = QStringLiteral("Cancelado por el cliente antes de la preparación.");
        } else {
            p.tiempoEstimadoMin = 15 + 5 * azar.bounded(4);
            p.aceptadoEn = p.fechaHora.addSecs(60 + azar.bounded(180));
            p.entregadoEn = p.aceptadoEn.addSecs(60LL * (p.tiempoEstimadoMin + (mod == Modalidad::Domicilio ? 12 + azar.bounded(14) : 2)));
            if (mod == Modalidad::Domicilio) {
                p.repartidor = repartidores[azar.bounded(repartidores.size())];
                p.vehiculo = p.repartidor == carlos ? vehCarlos : QStringLiteral("Bicicleta eléctrica negra");
            }
        }
        m_pedidos << p;
    }
}

QString DatosDemo::nuevoFolio(const QDateTime &momento)
{
    static const QString simbolos = QStringLiteral("ABCDEFGHJKLMNPQRSTUVWXYZ23456789");
    QString sufijo;
    for (int i = 0; i < 4; ++i) sufijo += simbolos[QRandomGenerator::global()->bounded(simbolos.size())];
    return QStringLiteral("QB-%1-%2").arg(momento.toString(QStringLiteral("yyMMdd")), sufijo);
}

QList<CategoriaVista> DatosDemo::categorias(bool soloActivas) const
{
    QList<CategoriaVista> lista;
    for (CategoriaVista c : m_categorias) {
        if (soloActivas && !c.activa) continue;
        c.platillos = int(std::count_if(m_platillos.begin(), m_platillos.end(), [&](const PlatilloVista &p) { return p.categoriaId == c.id; }));
        lista << c;
    }
    return lista;
}

QString DatosDemo::nombreCategoria(int id) const
{
    for (const auto &c : m_categorias) if (c.id == id) return c.nombre;
    return {};
}

QList<PlatilloVista> DatosDemo::platillos(int categoriaId, const QString &busqueda, bool soloActivos) const
{
    QList<PlatilloVista> lista;
    const QString termino = busqueda.simplified();
    for (PlatilloVista p : m_platillos) {
        const auto cat = std::find_if(m_categorias.begin(), m_categorias.end(), [&](const CategoriaVista &c) { return c.id == p.categoriaId; });
        if (soloActivos && (cat == m_categorias.end() || !cat->activa)) continue;
        if (categoriaId && p.categoriaId != categoriaId) continue;
        if (!termino.isEmpty() && !p.nombre.contains(termino, Qt::CaseInsensitive)) continue;
        if (cat != m_categorias.end()) { p.categoria = cat->nombre; p.iconoCategoria = cat->icono; }
        lista << p;
    }
    return lista;
}

const PlatilloVista *DatosDemo::platillo(int id) const
{
    for (const auto &p : m_platillos) if (p.id == id) return &p;
    return nullptr;
}

const ExtraVista *DatosDemo::extra(int id) const
{
    for (const auto &e : m_extras) if (e.id == id) return &e;
    return nullptr;
}

QList<ExtraVista> DatosDemo::extrasDe(int platilloId) const
{
    QList<ExtraVista> lista;
    if (const PlatilloVista *p = platillo(platilloId))
        for (int id : p->extras) if (const ExtraVista *e = extra(id)) lista << *e;
    return lista;
}

PedidoVista *DatosDemo::pedido(int id)
{
    for (auto &p : m_pedidos) if (p.id == id) return &p;
    return nullptr;
}

QList<PedidoVista> DatosDemo::pedidosDelCliente() const
{
    QList<PedidoVista> lista;
    for (const auto &p : m_pedidos) if (p.cliente == m_cliente.nombre) lista << p;
    std::sort(lista.begin(), lista.end(), [](const PedidoVista &a, const PedidoVista &b) { return a.fechaHora > b.fechaHora; });
    return lista;
}

QList<PedidoVista> DatosDemo::pedidosDelRepartidor(const QString &nombre, bool activos) const
{
    QList<PedidoVista> lista;
    for (const auto &p : m_pedidos)
        if (p.repartidor == nombre && estadoActivo(p.estado) == activos) lista << p;
    std::sort(lista.begin(), lista.end(), [activos](const PedidoVista &a, const PedidoVista &b) {
        return activos ? a.fechaHora < b.fechaHora : a.fechaHora > b.fechaHora; });
    return lista;
}

QList<UsuarioVista> DatosDemo::repartidoresActivos() const
{
    QList<UsuarioVista> lista;
    for (const auto &u : m_personal) if (u.rol == Rol::Repartidor && u.activo) lista << u;
    return lista;
}

void DatosDemo::guardarCategoria(const CategoriaVista &c)
{
    for (auto &e : m_categorias) if (e.id == c.id) { e = c; return; }
    CategoriaVista nueva = c;
    nueva.id = m_categorias.isEmpty() ? 1 : m_categorias.last().id + 1;
    m_categorias << nueva;
}

void DatosDemo::guardarPlatillo(const PlatilloVista &p)
{
    for (auto &e : m_platillos) if (e.id == p.id) { e = p; return; }
    PlatilloVista nuevo = p;
    nuevo.id = m_platillos.isEmpty() ? 1 : m_platillos.last().id + 1;
    m_platillos << nuevo;
}

void DatosDemo::guardarExtra(const ExtraVista &x)
{
    for (auto &e : m_extras) if (e.id == x.id) { e = x; return; }
    ExtraVista nuevo = x;
    nuevo.id = m_extras.isEmpty() ? 1 : m_extras.last().id + 1;
    m_extras << nuevo;
}

void DatosDemo::guardarPersonal(const UsuarioVista &u)
{
    for (auto &e : m_personal) if (e.id == u.id) { e = u; return; }
    UsuarioVista nuevo = u;
    nuevo.id = m_personal.isEmpty() ? 1 : m_personal.last().id + 1;
    m_personal << nuevo;
}

PedidoVista DatosDemo::registrarPedido(PedidoVista pedido)
{
    pedido.id = m_siguientePedido++;
    pedido.fechaHora = QDateTime::currentDateTime();
    pedido.folio = nuevoFolio(pedido.fechaHora);
    pedido.estado = EstadoPedido::Recibido;
    m_pedidos.prepend(pedido);
    return pedido;
}
