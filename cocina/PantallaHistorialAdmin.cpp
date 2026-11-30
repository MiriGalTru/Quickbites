#include "PantallaHistorialAdmin.h"
#include "ui/Componentes.h"
#include "ui/TablaPedidos.h"
#include "ui/VistaTicket.h"
#include "logica/Validador.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QComboBox>
#include <QDateEdit>
#include <QGridLayout>
#include <QLineEdit>
#include <QStackedWidget>
#include <QTableWidget>
#include <algorithm>

namespace {
QDateEdit *campoFecha(QWidget *padre)
{
    auto *d = new QDateEdit(padre);
    d->setCalendarPopup(true);
    d->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    d->setMaximumDate(QDate::currentDate());
    d->setMinimumDate(QDate(2020, 1, 1));
    return d;
}
}

PantallaHistorialAdmin::PantallaHistorialAdmin(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(14);
    col->addWidget(new EncabezadoPagina(QStringLiteral("Historial de pedidos"),
                                        QStringLiteral("Consulta pedidos pasados y en curso. Abre uno para ver su ticket completo."), this));

    auto *filtros = new Tarjeta(this, 18, 10);
    auto *g = new QGridLayout;
    g->setHorizontalSpacing(14);
    g->setVerticalSpacing(8);
    m_folio = new QLineEdit(filtros);
    m_folio->setPlaceholderText(QStringLiteral("QB-AAMMDD-XXXX"));
    m_folio->setMaxLength(14);
    m_folio->setClearButtonEnabled(true);
    m_filaFolio = new FilaCampo(QStringLiteral("Folio"), m_folio, QString(), filtros);
    m_desde = campoFecha(filtros);
    m_hasta = campoFecha(filtros);
    m_estado = new QComboBox(filtros);
    m_estado->addItem(QStringLiteral("Todos los estados"), -1);
    for (EstadoPedido e : todosLosEstados()) m_estado->addItem(textoEstado(e), int(e));
    m_cliente = new QLineEdit(filtros);
    m_cliente->setPlaceholderText(QStringLiteral("Nombre del cliente"));
    m_cliente->setClearButtonEnabled(true);
    m_cliente->setMaxLength(Validador::NOMBRE_MAX);
    m_repartidor = new QComboBox(filtros);
    g->addWidget(m_filaFolio, 0, 0);
    g->addWidget(new FilaCampo(QStringLiteral("Desde"), m_desde, QString(), filtros), 0, 1);
    g->addWidget(new FilaCampo(QStringLiteral("Hasta"), m_hasta, QString(), filtros), 0, 2);
    g->addWidget(new FilaCampo(QStringLiteral("Estado"), m_estado, QString(), filtros), 1, 0);
    g->addWidget(new FilaCampo(QStringLiteral("Cliente"), m_cliente, QString(), filtros), 1, 1);
    g->addWidget(new FilaCampo(QStringLiteral("Repartidor"), m_repartidor, QString(), filtros), 1, 2);
    for (int i = 0; i < 3; ++i) g->setColumnStretch(i, 1);
    auto *botones = new QVBoxLayout;
    botones->setSpacing(8);
    auto *buscarB = crearBoton(QStringLiteral("Buscar"), TipoBoton::Primario, QStringLiteral("buscar"), filtros);
    auto *limpiar = crearBoton(QStringLiteral("Limpiar filtros"), TipoBoton::Secundario, QString(), filtros);
    botones->addStretch(1);
    botones->addWidget(buscarB);
    botones->addWidget(limpiar);
    g->addLayout(botones, 0, 3, 2, 1);
    filtros->contenido()->addLayout(g);
    col->addWidget(filtros);
    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);

    m_estados = new QStackedWidget(this);
    m_tabla = TablaPedidos::crear({TablaPedidos::Folio, TablaPedidos::Fecha, TablaPedidos::Cliente, TablaPedidos::Repartidor,
                                   TablaPedidos::Total, TablaPedidos::Estado, TablaPedidos::Accion}, m_estados);
    m_estados->addWidget(m_tabla);
    m_estados->addWidget(new EstadoVacio(QStringLiteral("buscar"), QStringLiteral("No se encontraron movimientos para los criterios seleccionados"),
                                         QStringLiteral("Amplía el rango de fechas o quita algún filtro."), m_estados));
    col->addWidget(m_estados, 1);
    m_resumen = crearEtiqueta(QString(), "tenue", this);
    col->addWidget(m_resumen);

    connect(buscarB, &QPushButton::clicked, this, &PantallaHistorialAdmin::buscar);
    connect(m_folio, &QLineEdit::returnPressed, this, &PantallaHistorialAdmin::buscar);
    connect(m_cliente, &QLineEdit::returnPressed, this, &PantallaHistorialAdmin::buscar);
    connect(limpiar, &QPushButton::clicked, this, [this] { limpiarFiltros(); buscar(); });
    connect(m_tabla, &QTableWidget::cellActivated, this, [this](int fila, int) {
        if (fila >= 0 && fila < m_resultado.size()) { DialogoTicket d(m_resultado[fila], QStringLiteral("Detalle del pedido"), this); d.exec(); }
    });
    limpiarFiltros();
}

void PantallaHistorialAdmin::limpiarFiltros()
{
    m_folio->clear();
    m_cliente->clear();
    m_desde->setMaximumDate(QDate::currentDate());
    m_hasta->setMaximumDate(QDate::currentDate());
    m_desde->setDate(QDate::currentDate().addDays(-30));
    m_hasta->setDate(QDate::currentDate());
    m_estado->setCurrentIndex(0);
    m_repartidor->clear();
    m_repartidor->addItem(QStringLiteral("Todos"), QString());
    for (const auto &u : DatosDemo::instancia().personal())
        if (u.rol == Rol::Repartidor) m_repartidor->addItem(u.activo ? u.nombre : u.nombre + QStringLiteral(" (baja)"), u.nombre);
    m_filaFolio->limpiarError();
    m_aviso->ocultar();
}

void PantallaHistorialAdmin::recargar()
{
    buscar();
}

void PantallaHistorialAdmin::buscar()
{
    m_aviso->ocultar();
    m_filaFolio->limpiarError();
    const QDate desde = m_desde->date(), hasta = m_hasta->date();
    if (desde > hasta) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("La fecha de inicio no puede ser mayor a la fecha de fin"));
        m_desde->setFocus();
        return;
    }
    if (hasta > QDate::currentDate()) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Las fechas no pueden ser futuras."));
        return;
    }
    const QString folio = m_folio->text().trimmed().toUpper();
    if (!folio.isEmpty() && !Validador::folioValido(folio)) {
        m_filaFolio->setError(QStringLiteral("Formato: QB-AAMMDD-XXXX"));
        m_folio->setFocus();
        return;
    }
    const int estado = m_estado->currentData().toInt();
    const QString cliente = m_cliente->text().simplified();
    const QString repartidor = m_repartidor->currentData().toString();
    m_resultado.clear();
    for (const auto &p : DatosDemo::instancia().pedidos()) {
        if (!folio.isEmpty() && p.folio != folio) continue;
        if (folio.isEmpty() && (p.fechaHora.date() < desde || p.fechaHora.date() > hasta)) continue;
        if (estado >= 0 && int(p.estado) != estado) continue;
        if (!cliente.isEmpty() && !p.cliente.contains(cliente, Qt::CaseInsensitive)) continue;
        if (!repartidor.isEmpty() && p.repartidor != repartidor) continue;
        m_resultado << p;
    }
    std::sort(m_resultado.begin(), m_resultado.end(), [](const PedidoVista &a, const PedidoVista &b) { return a.fechaHora > b.fechaHora; });
    m_estados->setCurrentIndex(m_resultado.isEmpty() ? 1 : 0);
    TablaPedidos::llenar(m_tabla, m_resultado, [this](int fila) {
        DialogoTicket d(m_resultado[fila], QStringLiteral("Detalle del pedido"), this);
        d.exec();
    });
    Centavos total = 0;
    int validos = 0;
    for (const auto &p : m_resultado) if (p.estado != EstadoPedido::Cancelado) { total += p.total; ++validos; }
    m_resumen->setText(m_resultado.isEmpty() ? QString()
                                             : QStringLiteral("%1 pedido(s) encontrados · %2 sin cancelar · importe %3")
                                                   .arg(m_resultado.size()).arg(validos).arg(Dinero::formato(total)));
}
