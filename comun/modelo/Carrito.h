#pragma once
#include <QObject>
#include "Vistas.h"

// Línea del carrito: un platillo con una combinación concreta de extras y notas.
// El mismo platillo con extras o notas distintos genera otra línea (RF-10).
struct LineaCarrito {
    int platilloId = 0;
    QString platillo;
    QString iconoCategoria;
    Centavos precioBase = 0;
    QList<ExtraElegido> extras;
    int cantidad = 1;
    QString notas;

    Centavos precioUnitario() const;                 // precio base + extras
    Centavos subtotal() const;                       // (precio base + extras) × cantidad
    bool mismaConfiguracion(const LineaCarrito &otra) const;
    QString textoExtras() const;
};

// Carrito temporal en memoria del cliente (RF-10 a RF-14).
// Se recalcula después de cada cambio y avisa con la señal cambiado().
class Carrito : public QObject
{
    Q_OBJECT
public:
    explicit Carrito(QObject *padre = nullptr);

    // Devuelven un mensaje vacío si la operación fue válida.
    QString agregar(const LineaCarrito &linea);
    QString modificarCantidad(int indice, int cantidad);
    QString eliminar(int indice);
    void vaciar();

    const QList<LineaCarrito> &lineas() const { return m_lineas; }
    bool vacio() const { return m_lineas.isEmpty(); }
    int articulos() const;
    Centavos subtotal() const;

signals:
    void cambiado();

private:
    QList<LineaCarrito> m_lineas;
};
