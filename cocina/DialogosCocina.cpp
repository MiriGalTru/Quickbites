#include "DialogosCocina.h"
#include "ui/Componentes.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "logica/Validador.h"
#include "Configuracion.h"
#include <QBoxLayout>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QSpinBox>

// ------------------------------------------------------------------ Aceptar
DialogoAceptarPedido::DialogoAceptarPedido(const PedidoVista &pedido, QWidget *padre)
    : DialogoBase(QStringLiteral("Aceptar pedido %1").arg(pedido.folio),
                  QStringLiteral("Indica cuántos minutos tardará la preparación. El cliente verá este tiempo."), padre,
                  QStringLiteral("cocina"))
{
    setMinimumWidth(460);
    auto *rapidos = new QHBoxLayout;
    rapidos->setSpacing(8);
    m_minutos = new QSpinBox(this);
    m_minutos->setRange(0, Config::TIEMPO_PREPARACION_MAXIMO);
    m_minutos->setValue(0);
    m_minutos->setSuffix(QStringLiteral(" min"));
    m_minutos->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_minutos->setMinimumWidth(110);
    for (int m : {15, 25, 35, 45}) {
        auto *b = new QPushButton(QStringLiteral("%1 min").arg(m), this);
        b->setObjectName("chip");
        b->setCursor(Qt::PointingHandCursor);
        b->setAutoDefault(false);
        rapidos->addWidget(b);
        connect(b, &QPushButton::clicked, this, [this, m] { m_minutos->setValue(m); m_minutos->setFocus(); });
    }
    rapidos->addStretch(1);
    cuerpo()->addWidget(crearEtiqueta(QStringLiteral("Tiempos frecuentes"), "etiquetaCampo", this));
    cuerpo()->addLayout(rapidos);
    auto *fila = new FilaCampo(QStringLiteral("Tiempo estimado de preparación"), m_minutos,
                               QStringLiteral("Entre 1 y %1 minutos.").arg(Config::TIEMPO_PREPARACION_MAXIMO), this);
    cuerpo()->addWidget(fila);
    auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
    auto *aceptar = agregarBoton(QStringLiteral("Aceptar y preparar"), TipoBoton::Primario, QStringLiteral("check"));
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(aceptar, &QPushButton::clicked, this, [this, fila] {
        const QString error = Validador::tiempoPreparacion(m_minutos->value());
        fila->setError(error);
        if (error.isEmpty()) accept(); else m_minutos->setFocus();
    });
    m_minutos->setFocus();
}

int DialogoAceptarPedido::minutos() const { return m_minutos->value(); }

// ----------------------------------------------------------------- Cancelar
DialogoCancelarPedido::DialogoCancelarPedido(const PedidoVista &pedido, QWidget *padre)
    : DialogoBase(QStringLiteral("Cancelar pedido %1").arg(pedido.folio),
                  QStringLiteral("El cliente verá el pedido como cancelado. Esta acción no se puede deshacer."), padre,
                  QStringLiteral("alerta"))
{
    setMinimumWidth(480);
    m_motivo = new QPlainTextEdit(this);
    m_motivo->setPlaceholderText(QStringLiteral("Ej. se terminó un ingrediente, falla en cocina…"));
    m_motivo->setFixedHeight(90);
    m_motivo->setTabChangesFocus(true);
    cuerpo()->addWidget(new FilaCampo(QStringLiteral("Motivo (opcional)"), m_motivo,
                                      QStringLiteral("Máximo %1 caracteres.").arg(Validador::MOTIVO_MAX), this));
    connect(m_motivo, &QPlainTextEdit::textChanged, this, [this] {
        if (m_motivo->toPlainText().size() > Validador::MOTIVO_MAX) {
            const QSignalBlocker b(m_motivo);
            m_motivo->setPlainText(m_motivo->toPlainText().left(Validador::MOTIVO_MAX));
            m_motivo->moveCursor(QTextCursor::End);
        }
    });
    auto *volver = agregarBoton(QStringLiteral("Conservar pedido"));
    auto *cancelar = agregarBoton(QStringLiteral("Cancelar pedido"), TipoBoton::Primario, QStringLiteral("cerrar"));
    connect(volver, &QPushButton::clicked, this, &QDialog::reject);
    connect(cancelar, &QPushButton::clicked, this, &QDialog::accept);
    volver->setFocus();
}

QString DialogoCancelarPedido::motivo() const { return Validador::normalizarEspacios(m_motivo->toPlainText()); }

// ------------------------------------------------------------------ Asignar
DialogoAsignarRepartidor::DialogoAsignarRepartidor(const PedidoVista &pedido, const QList<UsuarioVista> &repartidores, QWidget *padre)
    : DialogoBase(QStringLiteral("Asignar repartidor"),
                  QStringLiteral("Pedido %1 · %2").arg(pedido.folio, pedido.direccion.enUnaLinea()), padre, QStringLiteral("moto")),
      m_repartidores(repartidores)
{
    setMinimumWidth(520);
    m_lista = new QListWidget(this);
    m_lista->setObjectName("listaOpciones");
    m_lista->setStyleSheet(QStringLiteral(
        "QListWidget#listaOpciones { background:transparent; border:none; outline:0; }"
        "QListWidget#listaOpciones::item { background:#FFFFFF; border:1px solid %1; border-radius:12px; margin-bottom:8px; }"
        "QListWidget#listaOpciones::item:hover { border-color:%2; }"
        "QListWidget#listaOpciones::item:selected { background:%3; border:2px solid %4; color:%5; }")
        .arg(Paleta::Borde, Paleta::Naranja, Paleta::RojoSuave, Paleta::Rojo, Paleta::Tinta));
    m_lista->setAccessibleName(QStringLiteral("Repartidores activos"));
    for (const auto &r : repartidores) {
        auto *item = new QListWidgetItem(m_lista);
        item->setSizeHint(QSize(0, 70));
        item->setData(Qt::AccessibleTextRole, r.nombre);
        auto *w = new QWidget;
        auto *f = new QHBoxLayout(w);
        f->setContentsMargins(14, 8, 14, 8);
        f->setSpacing(12);
        auto *ic = new QLabel(w);
        ic->setFixedSize(40, 40);
        ic->setAlignment(Qt::AlignCenter);
        ic->setStyleSheet(QStringLiteral("background:%1; border-radius:20px;").arg(Paleta::NaranjaSuave));
        ic->setPixmap(Iconos::pixmap(QStringLiteral("moto"), Paleta::color(Paleta::Rojo), 20));
        f->addWidget(ic);
        auto *t = new QVBoxLayout;
        t->setSpacing(1);
        auto *n = crearEtiqueta(r.nombre, QString(), w);
        n->setStyleSheet(QStringLiteral("font-weight:700;"));
        t->addWidget(n);
        t->addWidget(crearEtiqueta(r.vehiculo, "muyTenue", w));
        f->addLayout(t, 1);
        auto *carga = new InsigniaEstado(w);
        if (r.pedidosEnCurso == 0) carga->setPersonalizada(QStringLiteral("Disponible"), Paleta::ExitoSuave, Paleta::Exito);
        else carga->setPersonalizada(QStringLiteral("%1 en curso").arg(r.pedidosEnCurso), Paleta::AmarilloSuave, "#865800");
        f->addWidget(carga);
        w->setAttribute(Qt::WA_TransparentForMouseEvents);
        m_lista->setItemWidget(item, w);
    }
    if (repartidores.isEmpty()) {
        cuerpo()->addWidget(new EstadoVacio(QStringLiteral("moto"), QStringLiteral("No hay repartidores activos"),
                                            QStringLiteral("Da de alta o reactiva un repartidor en Personal."), this));
        m_lista->hide();
    }
    // La lista mide lo que ocupan sus repartidores (máximo 5 visibles, después desplaza).
    m_lista->setFixedHeight(qBound(1, int(repartidores.size()), 5) * 78 + 4);
    cuerpo()->addWidget(m_lista);
    auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
    auto *asignar = agregarBoton(QStringLiteral("Asignar"), TipoBoton::Primario, QStringLiteral("check"));
    asignar->setEnabled(false);
    connect(m_lista, &QListWidget::currentRowChanged, this, [asignar](int fila) { asignar->setEnabled(fila >= 0); });
    connect(m_lista, &QListWidget::itemDoubleClicked, this, &QDialog::accept);
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(asignar, &QPushButton::clicked, this, &QDialog::accept);
}

UsuarioVista DialogoAsignarRepartidor::repartidor() const
{
    const int fila = m_lista->currentRow();
    return fila >= 0 && fila < m_repartidores.size() ? m_repartidores[fila] : UsuarioVista();
}
