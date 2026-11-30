#pragma once
#include "modelo/Vistas.h"

// ===========================================================================
// DATOS DE EJEMPLO SOLO PARA LA VISTA PREVIA DEL FRONTEND.
// Viven en memoria y se pierden al cerrar. Al conectar MySQL las pantallas
// recibirán estas mismas estructuras desde los servicios y este archivo se retira.
// ===========================================================================
class DatosDemo
{
public:
    static DatosDemo &instancia();

    QList<CategoriaVista> categorias(bool soloActivas) const;
    QList<PlatilloVista> platillos(int categoriaId = 0, const QString &busqueda = QString(), bool soloActivos = false) const;
    const PlatilloVista *platillo(int id) const;
    QList<ExtraVista> extras() const { return m_extras; }
    QList<ExtraVista> extrasDe(int platilloId) const;
    const ExtraVista *extra(int id) const;

    QList<PedidoVista> &pedidos() { return m_pedidos; }
    PedidoVista *pedido(int id);
    QList<PedidoVista> pedidosDelCliente() const;
    QList<PedidoVista> pedidosDelRepartidor(const QString &nombre, bool activos) const;

    QList<UsuarioVista> &personal() { return m_personal; }
    UsuarioVista &cliente() { return m_cliente; }
    QList<UsuarioVista> repartidoresActivos() const;

    // Edición en memoria del catálogo (vista previa).
    void guardarCategoria(const CategoriaVista &c);
    void guardarPlatillo(const PlatilloVista &p);
    void guardarExtra(const ExtraVista &e);
    void guardarPersonal(const UsuarioVista &u);
    QString nombreCategoria(int id) const;

    PedidoVista registrarPedido(PedidoVista pedido);
    static QString nuevoFolio(const QDateTime &momento);

private:
    DatosDemo();
    void cargarCatalogo();
    void cargarPersonas();
    void cargarPedidos();
    LineaPedidoVista linea(int platilloId, int cantidad, const QList<int> &extras = {}, const QString &notas = {}) const;
    PedidoVista crear(EstadoPedido estado, int minutosAtras, Modalidad modalidad, MetodoPago pago,
                      const QString &cliente, const QString &telefono, const QList<LineaPedidoVista> &lineas);

    QList<CategoriaVista> m_categorias;
    QList<PlatilloVista> m_platillos;
    QList<ExtraVista> m_extras;
    QList<PedidoVista> m_pedidos;
    QList<UsuarioVista> m_personal;
    UsuarioVista m_cliente;
    int m_siguientePedido = 1;
};
