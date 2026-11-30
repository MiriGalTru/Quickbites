#include "Carrito.h"
#include "Configuracion.h"
#include <algorithm>

Centavos LineaCarrito::precioUnitario() const
{
    Centavos total = precioBase;
    for (const auto &e : extras) total += e.precio;
    return total;
}

Centavos LineaCarrito::subtotal() const
{
    return precioUnitario() * cantidad;
}

bool LineaCarrito::mismaConfiguracion(const LineaCarrito &otra) const
{
    if (platilloId != otra.platilloId || notas.trimmed() != otra.notas.trimmed()) return false;
    QList<int> a, b;
    for (const auto &e : extras) a << e.id;
    for (const auto &e : otra.extras) b << e.id;
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
}

QString LineaCarrito::textoExtras() const
{
    QStringList nombres;
    for (const auto &e : extras) nombres << e.nombre;
    return nombres.join(QStringLiteral(", "));
}

Carrito::Carrito(QObject *padre) : QObject(padre) {}

static QString errorCantidad(int cantidad)
{
    if (cantidad < 1 || cantidad > Config::CANTIDAD_MAXIMA_LINEA)
        return QStringLiteral("La cantidad debe ser un número entero entre 1 y %1.")
                .arg(Config::CANTIDAD_MAXIMA_LINEA);
    return {};
}

QString Carrito::agregar(const LineaCarrito &linea)
{
    const QString error = errorCantidad(linea.cantidad);
    if (!error.isEmpty()) return error;
    if (linea.notas.trimmed().size() > Config::NOTAS_MAXIMO)
        return QStringLiteral("Las notas admiten como máximo %1 caracteres.").arg(Config::NOTAS_MAXIMO);

    for (auto &existente : m_lineas) {
        if (!existente.mismaConfiguracion(linea)) continue;
        const int nueva = existente.cantidad + linea.cantidad;
        if (nueva > Config::CANTIDAD_MAXIMA_LINEA)
            return QStringLiteral("Ya tienes %1 de este platillo con la misma preparación. "
                                  "El máximo por línea es %2.")
                    .arg(existente.cantidad).arg(Config::CANTIDAD_MAXIMA_LINEA);
        existente.cantidad = nueva;
        emit cambiado();
        return {};
    }
    LineaCarrito copia = linea;
    copia.notas = linea.notas.trimmed();
    m_lineas.append(copia);
    emit cambiado();
    return {};
}

QString Carrito::modificarCantidad(int indice, int cantidad)
{
    if (indice < 0 || indice >= m_lineas.size()) return QStringLiteral("La línea ya no existe en el carrito.");
    const QString error = errorCantidad(cantidad);
    if (!error.isEmpty()) return error;
    if (m_lineas[indice].cantidad == cantidad) return {};
    m_lineas[indice].cantidad = cantidad;
    emit cambiado();
    return {};
}

QString Carrito::eliminar(int indice)
{
    if (indice < 0 || indice >= m_lineas.size()) return QStringLiteral("La línea ya no existe en el carrito.");
    m_lineas.removeAt(indice);
    emit cambiado();
    return {};
}

void Carrito::vaciar()
{
    if (m_lineas.isEmpty()) return;
    m_lineas.clear();
    emit cambiado();
}

int Carrito::articulos() const
{
    int n = 0;
    for (const auto &l : m_lineas) n += l.cantidad;
    return n;
}

Centavos Carrito::subtotal() const
{
    Centavos total = 0;
    for (const auto &l : m_lineas) total += l.subtotal();
    return total;
}
