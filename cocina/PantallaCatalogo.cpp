#include "PantallaCatalogo.h"
#include "DialogosCatalogo.h"
#include "ui/Componentes.h"
#include "ui/Dialogos.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "demo/DatosDemo.h"
#include <QAction>
#include <QBoxLayout>
#include <QComboBox>
#include <QHeaderView>
#include <QLineEdit>
#include <QTabBar>
#include <QTabWidget>
#include <QTableWidget>

namespace {

QTableWidget *crearTabla(const QStringList &titulos, int columnaElastica, QWidget *padre)
{
    auto *t = new QTableWidget(0, titulos.size(), padre);
    t->setHorizontalHeaderLabels(titulos);
    t->verticalHeader()->setVisible(false);
    t->verticalHeader()->setDefaultSectionSize(56);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setAlternatingRowColors(true);
    t->setShowGrid(false);
    t->setWordWrap(false);
    t->horizontalHeader()->setHighlightSections(false);
    t->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    for (int i = 0; i < titulos.size(); ++i)
        t->horizontalHeader()->setSectionResizeMode(i, i == columnaElastica ? QHeaderView::Stretch : QHeaderView::ResizeToContents);
    // Las dos últimas columnas contienen controles (interruptor y edición): ancho fijo suficiente.
    const int n = titulos.size();
    t->horizontalHeader()->setSectionResizeMode(n - 2, QHeaderView::Fixed);
    t->horizontalHeader()->setSectionResizeMode(n - 1, QHeaderView::Fixed);
    t->setColumnWidth(n - 2, 190);
    t->setColumnWidth(n - 1, 64);
    return t;
}

QTableWidgetItem *celda(const QString &texto, Qt::Alignment a = Qt::AlignLeft | Qt::AlignVCenter)
{
    auto *i = new QTableWidgetItem(texto);
    i->setTextAlignment(a);
    i->setToolTip(texto);
    return i;
}

// Interruptor + texto de estado dentro de una celda.
Interruptor *celdaInterruptor(QTableWidget *t, int fila, int col, bool activo, const QString &si, const QString &no, const QString &nombre)
{
    auto *w = new QWidget(t);
    auto *l = new QHBoxLayout(w);
    l->setContentsMargins(10, 0, 10, 0);
    l->setSpacing(8);
    auto *s = new Interruptor(w);
    s->setChecked(activo);
    s->setAccessibleName(QStringLiteral("%1: %2").arg(nombre, activo ? si : no));
    s->setToolTip(activo ? QStringLiteral("Marcar como %1").arg(no.toLower()) : QStringLiteral("Marcar como %1").arg(si.toLower()));
    l->addWidget(s);
    auto *e = crearEtiqueta(activo ? si : no, activo ? QString() : QStringLiteral("muyTenue"), w);
    if (activo) e->setStyleSheet(QStringLiteral("color:%1; font-weight:700;").arg(Paleta::Exito));
    l->addWidget(e);
    l->addStretch(1);
    t->setCellWidget(fila, col, w);
    t->setItem(fila, col, celda(QString()));
    return s;
}

QToolButton *celdaEditar(QTableWidget *t, int fila, int col, const QString &nombre)
{
    auto *w = new QWidget(t);
    auto *l = new QHBoxLayout(w);
    l->setContentsMargins(0, 0, 0, 0);
    l->setAlignment(Qt::AlignCenter);
    auto *b = crearBotonIcono(QStringLiteral("editar"), QStringLiteral("Editar %1").arg(nombre), w);
    l->addWidget(b);
    t->setCellWidget(fila, col, w);
    return b;
}

QWidget *barra(QWidget *padre, QHBoxLayout *&fila)
{
    auto *w = new QWidget(padre);
    fila = new QHBoxLayout(w);
    fila->setContentsMargins(0, 14, 0, 12);
    fila->setSpacing(10);
    return w;
}

QLineEdit *busqueda(const QString &texto, QWidget *padre)
{
    auto *b = new QLineEdit(padre);
    b->setPlaceholderText(texto);
    b->setClearButtonEnabled(true);
    b->setMinimumWidth(240);
    b->setAccessibleName(texto);
    b->addAction(Iconos::icono(QStringLiteral("buscar"), Paleta::color(Paleta::Texto3)), QLineEdit::LeadingPosition);
    return b;
}

}

PantallaCatalogo::PantallaCatalogo(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(10);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Catálogo"),
                                            QStringLiteral("Administra el menú y marca rápidamente lo que se agote durante el día."), this);
    auto *actualizar = crearBotonActualizar(QStringLiteral("Actualizar catálogo"), this);
    encabezado->acciones()->addWidget(actualizar);
    col->addWidget(encabezado);
    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);

    m_pestanas = new QTabWidget(this);
    m_pestanas->setDocumentMode(true);
    m_pestanas->tabBar()->setDrawBase(false);

    // ---- Platillos
    auto *tabP = new QWidget;
    auto *cp = new QVBoxLayout(tabP);
    cp->setContentsMargins(0, 0, 0, 0);
    QHBoxLayout *fp;
    cp->addWidget(barra(tabP, fp));
    m_buscarPlatillo = busqueda(QStringLiteral("Buscar platillo…"), tabP);
    m_filtroCategoria = new QComboBox(tabP);
    m_filtroCategoria->setMinimumWidth(200);
    m_filtroCategoria->setAccessibleName(QStringLiteral("Filtrar por categoría"));
    fp->addWidget(m_buscarPlatillo);
    fp->addWidget(m_filtroCategoria);
    fp->addStretch(1);
    auto *nuevoP = crearBoton(QStringLiteral("Nuevo platillo"), TipoBoton::Primario, QStringLiteral("agregar"), tabP);
    fp->addWidget(nuevoP);
    m_platillos = crearTabla({QStringLiteral("Platillo"), QStringLiteral("Categoría"), QStringLiteral("Precio base"),
                              QStringLiteral("Extras"), QStringLiteral("Disponibilidad"), QString()}, 0, tabP);
    cp->addWidget(m_platillos, 1);
    m_pestanas->addTab(tabP, Iconos::icono(QStringLiteral("menu"), Paleta::color(Paleta::Texto2), Paleta::color(Paleta::Rojo)), QStringLiteral("Platillos"));

    // ---- Categorías
    auto *tabC = new QWidget;
    auto *cc = new QVBoxLayout(tabC);
    cc->setContentsMargins(0, 0, 0, 0);
    QHBoxLayout *fc;
    cc->addWidget(barra(tabC, fc));
    auto *ayudaC = crearEtiqueta(QStringLiteral("Al desactivar una categoría, sus platillos dejan de mostrarse al cliente."), "tenue", tabC);
    fc->addWidget(ayudaC, 1);
    auto *nuevaC = crearBoton(QStringLiteral("Nueva categoría"), TipoBoton::Primario, QStringLiteral("agregar"), tabC);
    fc->addWidget(nuevaC);
    m_categorias = crearTabla({QStringLiteral("Categoría"), QStringLiteral("Platillos"), QStringLiteral("Estado"), QString()}, 0, tabC);
    cc->addWidget(m_categorias, 1);
    m_pestanas->addTab(tabC, Iconos::icono(QStringLiteral("categoria"), Paleta::color(Paleta::Texto2), Paleta::color(Paleta::Rojo)), QStringLiteral("Categorías"));

    // ---- Extras
    auto *tabE = new QWidget;
    auto *ce = new QVBoxLayout(tabE);
    ce->setContentsMargins(0, 0, 0, 0);
    QHBoxLayout *fe;
    ce->addWidget(barra(tabE, fe));
    m_buscarExtra = busqueda(QStringLiteral("Buscar extra…"), tabE);
    fe->addWidget(m_buscarExtra);
    fe->addStretch(1);
    auto *nuevoE = crearBoton(QStringLiteral("Nuevo extra"), TipoBoton::Primario, QStringLiteral("agregar"), tabE);
    fe->addWidget(nuevoE);
    m_extras = crearTabla({QStringLiteral("Extra"), QStringLiteral("Precio"), QStringLiteral("Se ofrece en"),
                           QStringLiteral("Disponibilidad"), QString()}, 0, tabE);
    ce->addWidget(m_extras, 1);
    m_pestanas->addTab(tabE, Iconos::icono(QStringLiteral("agregar"), Paleta::color(Paleta::Texto2), Paleta::color(Paleta::Rojo)), QStringLiteral("Extras"));
    col->addWidget(m_pestanas, 1);

    connect(actualizar, &QToolButton::clicked, this, [this] { m_aviso->ocultar(); recargar(); });
    connect(m_buscarPlatillo, &QLineEdit::textChanged, this, &PantallaCatalogo::llenarPlatillos);
    connect(m_filtroCategoria, &QComboBox::currentIndexChanged, this, &PantallaCatalogo::llenarPlatillos);
    connect(m_buscarExtra, &QLineEdit::textChanged, this, &PantallaCatalogo::llenarExtras);
    connect(nuevoP, &QPushButton::clicked, this, [this] {
        DialogoEdicionPlatillo d(nullptr, this);
        if (d.exec() != QDialog::Accepted) return;
        DatosDemo::instancia().guardarPlatillo(d.platillo());
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se agregó «%1» al catálogo.").arg(d.platillo().nombre));
        recargar();
    });
    connect(nuevaC, &QPushButton::clicked, this, [this] {
        DialogoCategoria d(nullptr, this);
        if (d.exec() != QDialog::Accepted) return;
        DatosDemo::instancia().guardarCategoria(d.categoria());
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se creó la categoría «%1».").arg(d.categoria().nombre));
        recargar();
    });
    connect(nuevoE, &QPushButton::clicked, this, [this] {
        DialogoExtra d(nullptr, this);
        if (d.exec() != QDialog::Accepted) return;
        DatosDemo::instancia().guardarExtra(d.extra());
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se agregó el extra «%1».").arg(d.extra().nombre));
        recargar();
    });
    recargar();
}

void PantallaCatalogo::mostrarPestana(int indice)
{
    m_pestanas->setCurrentIndex(indice);
}

void PantallaCatalogo::recargar()
{
    const int elegida = m_filtroCategoria->currentData().toInt();
    {
        const QSignalBlocker b(m_filtroCategoria);
        m_filtroCategoria->clear();
        m_filtroCategoria->addItem(QStringLiteral("Todas las categorías"), 0);
        for (const auto &c : DatosDemo::instancia().categorias(false))
            m_filtroCategoria->addItem(Iconos::icono(c.icono, Paleta::color(Paleta::Rojo)), c.nombre, c.id);
        m_filtroCategoria->setCurrentIndex(qMax(0, m_filtroCategoria->findData(elegida)));
    }
    llenarPlatillos();
    llenarCategorias();
    llenarExtras();
}

void PantallaCatalogo::llenarPlatillos()
{
    const auto lista = DatosDemo::instancia().platillos(m_filtroCategoria->currentData().toInt(), m_buscarPlatillo->text());
    m_platillos->clearContents();
    m_platillos->setRowCount(lista.size());
    for (int f = 0; f < lista.size(); ++f) {
        const PlatilloVista p = lista[f];
        auto *nombre = celda(p.nombre);
        QFont fuente = nombre->font();
        fuente.setBold(true);
        nombre->setFont(fuente);
        nombre->setToolTip(p.descripcion);
        m_platillos->setItem(f, 0, nombre);
        m_platillos->setItem(f, 1, celda(p.categoria));
        m_platillos->setItem(f, 2, celda(Dinero::formato(p.precioBase), Qt::AlignRight | Qt::AlignVCenter));
        m_platillos->setItem(f, 3, celda(p.extras.isEmpty() ? QStringLiteral("Sin extras") : QStringLiteral("%1 extras").arg(p.extras.size())));
        auto *s = celdaInterruptor(m_platillos, f, 4, p.disponible, QStringLiteral("Disponible"), QStringLiteral("Agotado"), p.nombre);
        connect(s, &Interruptor::toggled, this, [this, p](bool activo) {
            PlatilloVista cambio = p;
            cambio.disponible = activo;
            DatosDemo::instancia().guardarPlatillo(cambio);
            m_aviso->mostrar(AvisoEnLinea::Exito, activo ? QStringLiteral("«%1» vuelve a estar disponible.").arg(p.nombre)
                                                         : QStringLiteral("«%1» se marcó como agotado.").arg(p.nombre));
            QMetaObject::invokeMethod(this, &PantallaCatalogo::llenarPlatillos, Qt::QueuedConnection);
        });
        connect(celdaEditar(m_platillos, f, 5, p.nombre), &QToolButton::clicked, this, [this, p] {
            DialogoEdicionPlatillo d(&p, this);
            if (d.exec() != QDialog::Accepted) return;
            DatosDemo::instancia().guardarPlatillo(d.platillo());
            m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se guardaron los cambios de «%1».").arg(d.platillo().nombre));
            recargar();
        });
    }
}

void PantallaCatalogo::llenarCategorias()
{
    const auto lista = DatosDemo::instancia().categorias(false);
    m_categorias->clearContents();
    m_categorias->setRowCount(lista.size());
    for (int f = 0; f < lista.size(); ++f) {
        const CategoriaVista c = lista[f];
        auto *nombre = celda(c.nombre);
        nombre->setIcon(Iconos::icono(c.icono, Paleta::color(c.activa ? Paleta::Rojo : Paleta::Texto3)));
        QFont fuente = nombre->font();
        fuente.setBold(true);
        nombre->setFont(fuente);
        m_categorias->setItem(f, 0, nombre);
        m_categorias->setItem(f, 1, celda(QString::number(c.platillos), Qt::AlignCenter));
        auto *s = celdaInterruptor(m_categorias, f, 2, c.activa, QStringLiteral("Activa"), QStringLiteral("Inactiva"), c.nombre);
        connect(s, &Interruptor::toggled, this, [this, c, s](bool activa) {
            if (!activa && c.platillos > 0 &&
                !Dialogos::confirmar(this, QStringLiteral("¿Desactivar «%1»?").arg(c.nombre),
                                     QStringLiteral("Sus %1 platillos dejarán de mostrarse a los clientes hasta que la reactives.").arg(c.platillos),
                                     QStringLiteral("Desactivar"), true)) {
                const QSignalBlocker b(s);
                s->setChecked(true);
                return;
            }
            CategoriaVista cambio = c;
            cambio.activa = activa;
            DatosDemo::instancia().guardarCategoria(cambio);
            m_aviso->mostrar(AvisoEnLinea::Exito, activa ? QStringLiteral("La categoría «%1» está activa.").arg(c.nombre)
                                                         : QStringLiteral("La categoría «%1» se desactivó.").arg(c.nombre));
            QMetaObject::invokeMethod(this, &PantallaCatalogo::recargar, Qt::QueuedConnection);
        });
        connect(celdaEditar(m_categorias, f, 3, c.nombre), &QToolButton::clicked, this, [this, c] {
            DialogoCategoria d(&c, this);
            if (d.exec() != QDialog::Accepted) return;
            DatosDemo::instancia().guardarCategoria(d.categoria());
            m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se guardó la categoría «%1».").arg(d.categoria().nombre));
            recargar();
        });
    }
}

void PantallaCatalogo::llenarExtras()
{
    QList<ExtraVista> lista;
    const QString termino = m_buscarExtra->text().simplified();
    const auto platillos = DatosDemo::instancia().platillos();
    for (ExtraVista e : DatosDemo::instancia().extras()) {
        if (!termino.isEmpty() && !e.nombre.contains(termino, Qt::CaseInsensitive)) continue;
        e.platillosQueLoUsan = 0;
        for (const auto &p : platillos) if (p.extras.contains(e.id)) ++e.platillosQueLoUsan;
        lista << e;
    }
    m_extras->clearContents();
    m_extras->setRowCount(lista.size());
    for (int f = 0; f < lista.size(); ++f) {
        const ExtraVista e = lista[f];
        auto *nombre = celda(e.nombre);
        QFont fuente = nombre->font();
        fuente.setBold(true);
        nombre->setFont(fuente);
        m_extras->setItem(f, 0, nombre);
        m_extras->setItem(f, 1, celda(Dinero::formato(e.precio), Qt::AlignRight | Qt::AlignVCenter));
        m_extras->setItem(f, 2, celda(QStringLiteral("%1 platillo(s)").arg(e.platillosQueLoUsan)));
        auto *s = celdaInterruptor(m_extras, f, 3, e.disponible, QStringLiteral("Disponible"), QStringLiteral("Agotado"), e.nombre);
        connect(s, &Interruptor::toggled, this, [this, e](bool activo) {
            ExtraVista cambio = e;
            cambio.disponible = activo;
            DatosDemo::instancia().guardarExtra(cambio);
            m_aviso->mostrar(AvisoEnLinea::Exito, activo ? QStringLiteral("«%1» vuelve a estar disponible.").arg(e.nombre)
                                                         : QStringLiteral("«%1» se marcó como agotado.").arg(e.nombre));
            QMetaObject::invokeMethod(this, &PantallaCatalogo::llenarExtras, Qt::QueuedConnection);
        });
        connect(celdaEditar(m_extras, f, 4, e.nombre), &QToolButton::clicked, this, [this, e] {
            DialogoExtra d(&e, this);
            if (d.exec() != QDialog::Accepted) return;
            DatosDemo::instancia().guardarExtra(d.extra());
            m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se guardó el extra «%1».").arg(d.extra().nombre));
            recargar();
        });
    }
}
