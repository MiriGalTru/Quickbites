#pragma once
#include <QList>
#include <functional>
#include "modelo/Vistas.h"

class QTableWidget;
class QWidget;

// Tabla de pedidos reutilizada por los historiales de cliente, cocina y repartidor.
// Las columnas se eligen según el rol; nunca se muestran IDs internos.
namespace TablaPedidos {

enum Columna { Folio, Fecha, Cliente, Repartidor, Productos, Articulos, Modalidad, Pago, Total, Estado, Accion };

QTableWidget *crear(const QList<Columna> &columnas, QWidget *padre);
void llenar(QTableWidget *tabla, const QList<PedidoVista> &pedidos, const std::function<void(int)> &alAbrir);

}
