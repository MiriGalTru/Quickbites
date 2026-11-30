#pragma once
#include <QString>
#include <QStringList>
#include <QList>
#include <QDateTime>
#include "Dinero.h"

// Estructuras de lectura que reciben las pantallas. Las llenan los datos de
// ejemplo durante la vista previa y, después, los servicios conectados a MySQL.

enum class Rol { Cliente, AdministradorCocina, Repartidor };
enum class EstadoPedido { Recibido, EnPreparacion, Listo, EnCamino, Entregado, Cancelado };
enum class Modalidad { Domicilio, ParaLlevar };
enum class MetodoPago { Efectivo, Tarjeta, Transferencia };

inline QString textoRol(Rol r)
{
    switch (r) {
    case Rol::Cliente: return QStringLiteral("Cliente");
    case Rol::AdministradorCocina: return QStringLiteral("Administración/Cocina");
    case Rol::Repartidor: return QStringLiteral("Repartidor");
    }
    return {};
}

inline QString textoEstado(EstadoPedido e)
{
    switch (e) {
    case EstadoPedido::Recibido: return QStringLiteral("Recibido");
    case EstadoPedido::EnPreparacion: return QStringLiteral("En preparación");
    case EstadoPedido::Listo: return QStringLiteral("Listo");
    case EstadoPedido::EnCamino: return QStringLiteral("En camino");
    case EstadoPedido::Entregado: return QStringLiteral("Entregado");
    case EstadoPedido::Cancelado: return QStringLiteral("Cancelado");
    }
    return {};
}

inline QList<EstadoPedido> todosLosEstados()
{
    return { EstadoPedido::Recibido, EstadoPedido::EnPreparacion, EstadoPedido::Listo,
             EstadoPedido::EnCamino, EstadoPedido::Entregado, EstadoPedido::Cancelado };
}

inline bool estadoActivo(EstadoPedido e)
{
    return e != EstadoPedido::Entregado && e != EstadoPedido::Cancelado;
}

inline QString textoModalidad(Modalidad m)
{
    return m == Modalidad::Domicilio ? QStringLiteral("A domicilio") : QStringLiteral("Para llevar");
}

inline QString textoMetodo(MetodoPago m)
{
    switch (m) {
    case MetodoPago::Efectivo: return QStringLiteral("Efectivo");
    case MetodoPago::Tarjeta: return QStringLiteral("Tarjeta");
    case MetodoPago::Transferencia: return QStringLiteral("Transferencia");
    }
    return {};
}

inline QString iconoMetodo(MetodoPago m)
{
    switch (m) {
    case MetodoPago::Efectivo: return QStringLiteral("efectivo");
    case MetodoPago::Tarjeta: return QStringLiteral("tarjeta");
    case MetodoPago::Transferencia: return QStringLiteral("transferencia");
    }
    return {};
}

struct Direccion {
    QString calleNumero;
    QString colonia;
    QString codigoPostal;
    QString referencias;

    bool vacia() const { return calleNumero.trimmed().isEmpty(); }
    QString enUnaLinea() const
    {
        if (vacia()) return {};
        return QStringLiteral("%1, Col. %2, C.P. %3").arg(calleNumero, colonia, codigoPostal);
    }
    bool operator==(const Direccion &o) const
    {
        return calleNumero == o.calleNumero && colonia == o.colonia
            && codigoPostal == o.codigoPostal && referencias == o.referencias;
    }
};

struct CategoriaVista {
    int id = 0;
    QString nombre;
    QString icono;          // nombre del icono SVG que la representa
    bool activa = true;
    int platillos = 0;
};

struct ExtraVista {
    int id = 0;
    QString nombre;
    Centavos precio = 0;
    bool disponible = true;
    int platillosQueLoUsan = 0;
};

struct PlatilloVista {
    int id = 0;
    int categoriaId = 0;
    QString categoria;
    QString iconoCategoria;
    QString nombre;
    QString descripcion;
    Centavos precioBase = 0;
    bool disponible = true;
    QList<int> extras;      // extras que aplican a este platillo
};

struct ExtraElegido {
    int id = 0;
    QString nombre;
    Centavos precio = 0;
};

struct LineaPedidoVista {
    QString platillo;
    QList<ExtraElegido> extras;
    int cantidad = 1;
    Centavos precioUnitario = 0;   // precio base + extras, congelado al registrar
    QString notas;
    Centavos subtotal() const { return precioUnitario * cantidad; }
    QString textoExtras() const
    {
        QStringList nombres;
        for (const auto &e : extras) nombres << e.nombre;
        return nombres.join(QStringLiteral(", "));
    }
};

struct PedidoVista {
    int id = 0;
    QString folio;
    QDateTime fechaHora;
    QString cliente;
    QString telefonoCliente;
    Direccion direccion;
    Modalidad modalidad = Modalidad::Domicilio;
    MetodoPago metodoPago = MetodoPago::Efectivo;
    EstadoPedido estado = EstadoPedido::Recibido;
    QList<LineaPedidoVista> lineas;
    Centavos subtotal = 0;
    Centavos envio = 0;
    Centavos total = 0;
    int tiempoEstimadoMin = 0;     // 0 = aún no aceptado por cocina
    QDateTime aceptadoEn;
    QDateTime entregadoEn;
    QString repartidor;
    QString vehiculo;
    QString motivoCancelacion;

    int articulos() const
    {
        int n = 0;
        for (const auto &l : lineas) n += l.cantidad;
        return n;
    }
};

struct UsuarioVista {
    int id = 0;
    Rol rol = Rol::Cliente;
    QString nombre;
    QString correo;
    QString telefono;
    Direccion direccion;     // solo clientes
    QString vehiculo;        // solo repartidores
    bool activo = true;
    int pedidosEnCurso = 0;  // solo repartidores
};
