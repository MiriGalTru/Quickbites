#include "PantallaReportes.h"
#include "GraficaBarras.h"
#include "ui/Componentes.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QComboBox>
#include <QDateEdit>
#include <QGridLayout>
#include <QMap>
#include <QScrollArea>
#include <algorithm>

PantallaReportes::PantallaReportes(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(14);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Reportes"),
                                            QStringLiteral("Resumen del negocio en el periodo elegido. Los ingresos consideran solo pedidos entregados."), this);
    col->addWidget(encabezado);

    auto *filtros = new QHBoxLayout;
    filtros->setSpacing(10);
    auto fecha = [this]() {
        auto *d = new QDateEdit(this);
        d->setCalendarPopup(true);
        d->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
        d->setMaximumDate(QDate::currentDate());
        return d;
    };
    m_desde = fecha();
    m_hasta = fecha();
    m_desde->setDate(QDate::currentDate().addDays(-14));
    m_hasta->setDate(QDate::currentDate());
    m_categoria = new QComboBox(this);
    m_categoria->addItem(QStringLiteral("Todas las categorías"), 0);
    for (const auto &c : DatosDemo::instancia().categorias(false))
        m_categoria->addItem(Iconos::icono(c.icono, Paleta::color(Paleta::Rojo)), c.nombre, c.id);
    filtros->addWidget(crearEtiqueta(QStringLiteral("Desde"), "etiquetaCampo", this));
    filtros->addWidget(m_desde);
    filtros->addWidget(crearEtiqueta(QStringLiteral("Hasta"), "etiquetaCampo", this));
    filtros->addWidget(m_hasta);
    filtros->addWidget(m_categoria);
    auto *generarB = crearBoton(QStringLiteral("Generar reporte"), TipoBoton::Primario, QStringLiteral("reportes"), this);
    filtros->addWidget(generarB);
    filtros->addStretch(1);
    col->addLayout(filtros);
    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);

    auto *lienzo = new QWidget;
    auto *l = new QVBoxLayout(lienzo);
    l->setContentsMargins(0, 0, 8, 0);
    l->setSpacing(14);
    auto *metricas = new QGridLayout;
    metricas->setSpacing(12);
    m_ingresos = new IndicadorMetrica(QStringLiteral("Ingresos"), QStringLiteral("efectivo"), Paleta::Rojo, lienzo);
    m_pedidos = new IndicadorMetrica(QStringLiteral("Pedidos entregados"), QStringLiteral("check"), Paleta::Exito, lienzo);
    m_ticket = new IndicadorMetrica(QStringLiteral("Ticket promedio"), QStringLiteral("pedidos"), Paleta::Naranja, lienzo);
    m_preparacion = new IndicadorMetrica(QStringLiteral("Preparación promedio"), QStringLiteral("cocina"), Paleta::Naranja, lienzo);
    m_entrega = new IndicadorMetrica(QStringLiteral("Atención total promedio"), QStringLiteral("reloj"), Paleta::Info, lienzo);
    m_cancelados = new IndicadorMetrica(QStringLiteral("Cancelados"), QStringLiteral("cerrar"), Paleta::Gris, lienzo);
    const QList<IndicadorMetrica *> todas = {m_ingresos, m_pedidos, m_ticket, m_preparacion, m_entrega, m_cancelados};
    for (int i = 0; i < todas.size(); ++i) metricas->addWidget(todas[i], i / 3, i % 3);
    l->addLayout(metricas);

    auto *graficas = new QHBoxLayout;
    graficas->setSpacing(16);
    auto *t1 = new Tarjeta(lienzo, 20, 10);
    t1->contenido()->addWidget(crearEtiqueta(QStringLiteral("Platillos más vendidos"), "seccion", t1));
    t1->contenido()->addWidget(crearEtiqueta(QStringLiteral("Unidades vendidas en pedidos entregados"), "muyTenue", t1));
    m_ranking = new GraficaBarras(GraficaBarras::Horizontal, t1);
    m_ranking->setMinimumHeight(196);
    t1->contenido()->addWidget(m_ranking, 1);
    auto *t2 = new Tarjeta(lienzo, 20, 10);
    t2->contenido()->addWidget(crearEtiqueta(QStringLiteral("Horarios pico"), "seccion", t2));
    t2->contenido()->addWidget(crearEtiqueta(QStringLiteral("Pedidos recibidos por hora del día"), "muyTenue", t2));
    m_horas = new GraficaBarras(GraficaBarras::Vertical, t2);
    m_horas->setMinimumHeight(196);
    t2->contenido()->addWidget(m_horas, 1);
    graficas->addWidget(t1, 1);
    graficas->addWidget(t2, 1);
    l->addLayout(graficas);
    l->addStretch(1);
    col->addWidget(envolverEnScroll(lienzo, this), 1);

    connect(generarB, &QPushButton::clicked, this, &PantallaReportes::generar);
    generar();
}

void PantallaReportes::generar()
{
    m_aviso->ocultar();
    const QDate desde = m_desde->date(), hasta = m_hasta->date();
    if (desde > hasta) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("La fecha de inicio no puede ser mayor a la fecha de fin"));
        return;
    }
    const int categoria = m_categoria->currentData().toInt();
    QSet<QString> platillosCategoria;
    for (const auto &p : DatosDemo::instancia().platillos(categoria)) platillosCategoria.insert(p.nombre);

    Centavos ingresos = 0;
    int entregados = 0, cancelados = 0;
    qint64 sumaPrep = 0, sumaTotal = 0;
    int nPrep = 0, nTotal = 0;
    QMap<QString, int> unidades;
    QMap<int, int> porHora;
    for (const auto &p : DatosDemo::instancia().pedidos()) {
        const QDate d = p.fechaHora.date();
        if (d < desde || d > hasta) continue;
        bool incluye = categoria == 0;
        for (const auto &l : p.lineas) if (platillosCategoria.contains(l.platillo)) incluye = true;
        if (!incluye) continue;
        porHora[p.fechaHora.time().hour()]++;
        if (p.estado == EstadoPedido::Cancelado) { ++cancelados; continue; }
        if (p.estado != EstadoPedido::Entregado) continue;
        ++entregados;
        ingresos += p.total;
        for (const auto &l : p.lineas) if (categoria == 0 || platillosCategoria.contains(l.platillo)) unidades[l.platillo] += l.cantidad;
        if (p.tiempoEstimadoMin > 0) { sumaPrep += p.tiempoEstimadoMin; ++nPrep; }
        if (p.entregadoEn.isValid()) { sumaTotal += p.fechaHora.secsTo(p.entregadoEn) / 60; ++nTotal; }
    }
    if (entregados == 0 && cancelados == 0) m_aviso->mostrar(AvisoEnLinea::Info, QStringLiteral("No se encontraron movimientos para los criterios seleccionados"));
    m_ingresos->setValor(Dinero::formato(ingresos), QStringLiteral("%1 al %2").arg(desde.toString(QStringLiteral("dd/MM")), hasta.toString(QStringLiteral("dd/MM"))));
    m_pedidos->setValor(QString::number(entregados));
    m_ticket->setValor(entregados ? Dinero::formato(ingresos / entregados) : QStringLiteral("—"));
    m_preparacion->setValor(nPrep ? QStringLiteral("%1 min").arg(sumaPrep / nPrep) : QStringLiteral("—"), QStringLiteral("Tiempo estimado por cocina"));
    m_entrega->setValor(nTotal ? QStringLiteral("%1 min").arg(sumaTotal / nTotal) : QStringLiteral("—"), QStringLiteral("Desde que se recibe hasta la entrega"));
    m_cancelados->setValor(QString::number(cancelados));

    QList<QPair<QString, double>> ranking;
    for (auto it = unidades.begin(); it != unidades.end(); ++it) ranking << qMakePair(it.key(), double(it.value()));
    std::sort(ranking.begin(), ranking.end(), [](const auto &a, const auto &b) { return a.second > b.second; });
    if (ranking.size() > 8) ranking = ranking.mid(0, 8);
    m_ranking->setDatos(ranking, QStringLiteral("u."));
    QList<QPair<QString, double>> horas;
    for (int h = 11; h <= 22; ++h) horas << qMakePair(QStringLiteral("%1h").arg(h), double(porHora.value(h)));
    m_horas->setDatos(horas, QStringLiteral("pedidos"));
}
