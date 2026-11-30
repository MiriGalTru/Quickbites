#include "TablaPedidos.h"
#include "Componentes.h"
#include <QBoxLayout>
#include <QHeaderView>
#include <QTableWidget>

namespace TablaPedidos {

static QString titulo(Columna c)
{
    switch (c) {
    case Folio: return QStringLiteral("Folio");
    case Fecha: return QStringLiteral("Fecha y hora");
    case Cliente: return QStringLiteral("Cliente");
    case Repartidor: return QStringLiteral("Repartidor");
    case Productos: return QStringLiteral("Productos");
    case Articulos: return QStringLiteral("Artículos");
    case Modalidad: return QStringLiteral("Modalidad");
    case Pago: return QStringLiteral("Pago");
    case Total: return QStringLiteral("Total");
    case Estado: return QStringLiteral("Estado");
    case Accion: return QString();
    }
    return {};
}

QTableWidget *crear(const QList<Columna> &columnas, QWidget *padre)
{
    auto *t = new QTableWidget(padre);
    t->setColumnCount(columnas.size());
    QStringList titulos;
    QVariantList ids;
    for (Columna c : columnas) { titulos << titulo(c); ids << int(c); }
    t->setHorizontalHeaderLabels(titulos);
    t->setProperty("columnas", ids);
    t->verticalHeader()->setVisible(false);
    t->verticalHeader()->setDefaultSectionSize(52);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setAlternatingRowColors(true);
    t->setShowGrid(false);
    t->setWordWrap(false);
    t->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    t->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    t->setFocusPolicy(Qt::StrongFocus);
    auto *cab = t->horizontalHeader();
    cab->setHighlightSections(false);
    cab->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    cab->setMinimumSectionSize(60);
    for (int i = 0; i < columnas.size(); ++i) {
        const Columna c = columnas[i];
        if (c == Productos || c == Cliente || c == Repartidor) cab->setSectionResizeMode(i, QHeaderView::Stretch);
        else if (c == Accion) { cab->setSectionResizeMode(i, QHeaderView::Fixed); t->setColumnWidth(i, 64); }
        else if (c == Estado) { cab->setSectionResizeMode(i, QHeaderView::Fixed); t->setColumnWidth(i, 160); }
        else cab->setSectionResizeMode(i, QHeaderView::ResizeToContents);
    }
    if (!columnas.contains(Productos) && !columnas.contains(Cliente))
        cab->setSectionResizeMode(columnas.indexOf(Fecha) >= 0 ? columnas.indexOf(Fecha) : 0, QHeaderView::Stretch);
    t->setAccessibleName(QStringLiteral("Tabla de pedidos"));
    return t;
}

void llenar(QTableWidget *tabla, const QList<PedidoVista> &pedidos, const std::function<void(int)> &alAbrir)
{
    QList<Columna> columnas;
    for (const QVariant &v : tabla->property("columnas").toList()) columnas << static_cast<Columna>(v.toInt());
    const QLocale es(QLocale::Spanish, QLocale::Mexico);
    tabla->clearContents();
    tabla->setRowCount(pedidos.size());
    for (int fila = 0; fila < pedidos.size(); ++fila) {
        const PedidoVista &p = pedidos[fila];
        for (int col = 0; col < columnas.size(); ++col) {
            QString texto;
            Qt::Alignment alineacion = Qt::AlignLeft | Qt::AlignVCenter;
            switch (columnas[col]) {
            case Folio: texto = p.folio; break;
            case Fecha: texto = es.toString(p.fechaHora, QStringLiteral("dd/MM/yyyy HH:mm")); break;
            case Cliente: texto = p.cliente; break;
            case Repartidor: texto = p.repartidor.isEmpty() ? QStringLiteral("—") : p.repartidor; break;
            case Productos: {
                QStringList partes;
                for (const auto &l : p.lineas) partes << QStringLiteral("%1× %2").arg(l.cantidad).arg(l.platillo);
                texto = partes.join(QStringLiteral(", "));
                break;
            }
            case Articulos: texto = QString::number(p.articulos()); alineacion = Qt::AlignCenter; break;
            case Modalidad: texto = textoModalidad(p.modalidad); break;
            case Pago: texto = textoMetodo(p.metodoPago); break;
            case Total: texto = Dinero::formato(p.total); alineacion = Qt::AlignRight | Qt::AlignVCenter; break;
            case Estado: {
                auto *celda = new QWidget(tabla);
                auto *l = new QHBoxLayout(celda);
                l->setContentsMargins(8, 0, 8, 0);
                auto *ins = new InsigniaEstado(celda);
                ins->setEstado(p.estado);
                l->addWidget(ins);
                l->addStretch(1);
                tabla->setCellWidget(fila, col, celda);
                texto = textoEstado(p.estado);   // para lectores de pantalla y orden
                break;
            }
            case Accion: {
                auto *celda = new QWidget(tabla);
                auto *l = new QHBoxLayout(celda);
                l->setContentsMargins(0, 0, 0, 0);
                l->setAlignment(Qt::AlignCenter);
                auto *ver = crearBotonIcono(QStringLiteral("ver"), QStringLiteral("Ver detalle y ticket de %1").arg(p.folio), celda);
                l->addWidget(ver);
                QObject::connect(ver, &QToolButton::clicked, tabla, [alAbrir, fila] { alAbrir(fila); });
                tabla->setCellWidget(fila, col, celda);
                break;
            }
            }
            auto *item = new QTableWidgetItem(columnas[col] == Estado ? QString() : texto);
            item->setTextAlignment(alineacion);
            item->setData(Qt::AccessibleTextRole, texto);
            if (columnas[col] == Folio) { QFont f = item->font(); f.setBold(true); item->setFont(f); }
            if (columnas[col] == Productos) item->setToolTip(texto);
            tabla->setItem(fila, col, item);
        }
    }
}

}
