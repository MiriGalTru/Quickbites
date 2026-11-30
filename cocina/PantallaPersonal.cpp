#include "PantallaPersonal.h"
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
#include <QStackedWidget>
#include <QTableWidget>

PantallaPersonal::PantallaPersonal(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(14);
    auto *encabezado = new EncabezadoPagina(QStringLiteral("Personal"),
                                            QStringLiteral("Cuentas de Administración/Cocina y de Repartidores. Las bajas son lógicas y se pueden revertir."), this);
    auto *nuevo = crearBoton(QStringLiteral("Nuevo integrante"), TipoBoton::Primario, QStringLiteral("agregar"), this);
    encabezado->acciones()->addWidget(nuevo);
    col->addWidget(encabezado);

    auto *filtros = new QHBoxLayout;
    filtros->setSpacing(10);
    m_buscar = new QLineEdit(this);
    m_buscar->setPlaceholderText(QStringLiteral("Buscar por nombre o correo…"));
    m_buscar->setClearButtonEnabled(true);
    m_buscar->setMinimumWidth(280);
    m_buscar->setAccessibleName(QStringLiteral("Buscar integrante"));
    m_buscar->addAction(Iconos::icono(QStringLiteral("buscar"), Paleta::color(Paleta::Texto3)), QLineEdit::LeadingPosition);
    m_rol = new QComboBox(this);
    m_rol->setAccessibleName(QStringLiteral("Filtrar por rol"));
    m_rol->addItem(QStringLiteral("Todos los roles"), -1);
    m_rol->addItem(textoRol(Rol::AdministradorCocina), int(Rol::AdministradorCocina));
    m_rol->addItem(textoRol(Rol::Repartidor), int(Rol::Repartidor));
    m_estado = new QComboBox(this);
    m_estado->setAccessibleName(QStringLiteral("Filtrar por estado"));
    m_estado->addItem(QStringLiteral("Activos"), 1);
    m_estado->addItem(QStringLiteral("De baja"), 0);
    m_estado->addItem(QStringLiteral("Todos"), -1);
    filtros->addWidget(m_buscar);
    filtros->addWidget(m_rol);
    filtros->addWidget(m_estado);
    filtros->addStretch(1);
    col->addLayout(filtros);
    m_aviso = new AvisoEnLinea(this);
    col->addWidget(m_aviso);

    m_estados = new QStackedWidget(this);
    m_tabla = new QTableWidget(0, 6, m_estados);
    m_tabla->setHorizontalHeaderLabels({QStringLiteral("Nombre"), QStringLiteral("Correo"), QStringLiteral("Teléfono"),
                                        QStringLiteral("Rol"), QStringLiteral("Estado"), QString()});
    m_tabla->verticalHeader()->setVisible(false);
    m_tabla->verticalHeader()->setDefaultSectionSize(56);
    m_tabla->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tabla->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tabla->setAlternatingRowColors(true);
    m_tabla->setShowGrid(false);
    m_tabla->setWordWrap(false);
    m_tabla->horizontalHeader()->setHighlightSections(false);
    m_tabla->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    // Nombre y correo comparten el espacio libre; teléfono y rol a su contenido;
    // estado y acciones con ancho fijo porque contienen controles. El vehículo
    // del repartidor se muestra como ayuda del rol y en la edición.
    auto *cab = m_tabla->horizontalHeader();
    cab->setSectionResizeMode(0, QHeaderView::Stretch);
    cab->setSectionResizeMode(1, QHeaderView::Stretch);
    cab->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    cab->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    cab->setSectionResizeMode(4, QHeaderView::Fixed);
    cab->setSectionResizeMode(5, QHeaderView::Fixed);
    m_tabla->setColumnWidth(4, 200);
    m_tabla->setColumnWidth(5, 96);
    m_estados->addWidget(m_tabla);
    m_vacio = new EstadoVacio(QStringLiteral("personal"), QStringLiteral("No hay integrantes con esos filtros"),
                              QStringLiteral("Cambia la búsqueda, el rol o el estado."), m_estados);
    m_estados->addWidget(m_vacio);
    col->addWidget(m_estados, 1);

    connect(m_buscar, &QLineEdit::textChanged, this, &PantallaPersonal::recargar);
    connect(m_rol, &QComboBox::currentIndexChanged, this, &PantallaPersonal::recargar);
    connect(m_estado, &QComboBox::currentIndexChanged, this, &PantallaPersonal::recargar);
    connect(nuevo, &QPushButton::clicked, this, [this] {
        DialogoPersonal d(nullptr, m_sesion, this);
        if (d.exec() != QDialog::Accepted) return;
        DatosDemo::instancia().guardarPersonal(d.usuario());
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se creó la cuenta de %1 (%2).").arg(d.usuario().nombre, textoRol(d.usuario().rol)));
        recargar();
    });
}

void PantallaPersonal::recargar()
{
    const QString termino = m_buscar->text().simplified();
    const int rol = m_rol->currentData().toInt();
    const int estado = m_estado->currentData().toInt();
    QList<UsuarioVista> lista;
    for (const auto &u : DatosDemo::instancia().personal()) {
        if (rol >= 0 && int(u.rol) != rol) continue;
        if (estado >= 0 && u.activo != bool(estado)) continue;
        if (!termino.isEmpty() && !u.nombre.contains(termino, Qt::CaseInsensitive) && !u.correo.contains(termino, Qt::CaseInsensitive)) continue;
        lista << u;
    }
    m_estados->setCurrentIndex(lista.isEmpty() ? 1 : 0);
    m_tabla->clearContents();
    m_tabla->setRowCount(lista.size());
    for (int f = 0; f < lista.size(); ++f) {
        const UsuarioVista u = lista[f];
        auto item = [&](int c, const QString &t) {
            auto *i = new QTableWidgetItem(t);
            i->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            i->setToolTip(t);
            m_tabla->setItem(f, c, i);
            return i;
        };
        auto *nombre = item(0, u.id == m_sesion ? u.nombre + QStringLiteral(" (tú)") : u.nombre);
        QFont fuente = nombre->font();
        fuente.setBold(true);
        nombre->setFont(fuente);
        item(1, u.correo);
        item(2, u.telefono);
        auto *rol = item(3, textoRol(u.rol));
        rol->setIcon(Iconos::icono(u.rol == Rol::Repartidor ? QStringLiteral("moto") : QStringLiteral("cocina"), Paleta::color(Paleta::Texto2)));
        if (u.rol == Rol::Repartidor) rol->setToolTip(QStringLiteral("Vehículo: ") + u.vehiculo);
        item(4, QString());
        auto *celdaEstado = new QWidget(m_tabla);
        auto *le = new QHBoxLayout(celdaEstado);
        le->setContentsMargins(8, 0, 8, 0);
        auto *ins = new InsigniaEstado(celdaEstado);
        if (u.activo) ins->setPersonalizada(QStringLiteral("Activo"), Paleta::ExitoSuave, Paleta::Exito);
        else ins->setPersonalizada(QStringLiteral("De baja"), Paleta::GrisSuave, Paleta::Gris);
        le->addWidget(ins);
        if (u.rol == Rol::Repartidor && u.pedidosEnCurso > 0) {
            auto *carga = new InsigniaEstado(celdaEstado);
            carga->setPersonalizada(QStringLiteral("%1 en curso").arg(u.pedidosEnCurso), Paleta::AmarilloSuave, "#865800");
            le->addWidget(carga);
        }
        le->addStretch(1);
        m_tabla->setCellWidget(f, 4, celdaEstado);

        auto *acciones = new QWidget(m_tabla);
        auto *la = new QHBoxLayout(acciones);
        la->setContentsMargins(4, 0, 4, 0);
        la->setSpacing(2);
        auto *editar = crearBotonIcono(QStringLiteral("editar"), QStringLiteral("Editar a %1").arg(u.nombre), acciones);
        auto *estadoB = crearBotonIcono(u.activo ? QStringLiteral("bloquear") : QStringLiteral("check"),
                                        u.activo ? QStringLiteral("Dar de baja a %1").arg(u.nombre) : QStringLiteral("Reactivar a %1").arg(u.nombre),
                                        acciones, Paleta::color(u.activo ? Paleta::Error : Paleta::Exito));
        if (u.id == m_sesion) {
            estadoB->setEnabled(false);
            estadoB->setToolTip(QStringLiteral("No puedes dar de baja tu propia cuenta"));
        }
        la->addWidget(editar);
        la->addWidget(estadoB);
        m_tabla->setCellWidget(f, 5, acciones);
        const int id = u.id;
        connect(editar, &QToolButton::clicked, this, [this, u] {
            DialogoPersonal d(&u, m_sesion, this);
            if (d.exec() != QDialog::Accepted) return;
            DatosDemo::instancia().guardarPersonal(d.usuario());
            m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("Se guardaron los datos de %1.").arg(d.usuario().nombre));
            recargar();
        });
        connect(estadoB, &QToolButton::clicked, this, [this, id] { cambiarEstado(id); });
    }
}

void PantallaPersonal::cambiarEstado(int id)
{
    auto &personal = DatosDemo::instancia().personal();
    UsuarioVista *u = nullptr;
    for (auto &x : personal) if (x.id == id) u = &x;
    if (!u) return;
    if (u->activo) {
        if (u->id == m_sesion) { m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("No puedes dar de baja tu propia cuenta.")); return; }
        if (u->rol == Rol::AdministradorCocina) {
            int admins = 0;
            for (const auto &x : personal) if (x.rol == Rol::AdministradorCocina && x.activo) ++admins;
            if (admins <= 1) { m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("No se puede dar de baja al último administrador activo.")); return; }
        }
        if (u->rol == Rol::Repartidor && u->pedidosEnCurso > 0) {
            m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("%1 tiene %2 pedido(s) en curso. Espera a que los entregue.")
                                                      .arg(u->nombre).arg(u->pedidosEnCurso));
            return;
        }
        if (!Dialogos::confirmar(this, QStringLiteral("¿Dar de baja a %1?").arg(u->nombre),
                                 QStringLiteral("Ya no podrá iniciar sesión. Su historial se conserva y podrás reactivarlo después."),
                                 QStringLiteral("Dar de baja"), true))
            return;
        u->activo = false;
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("%1 fue dado de baja.").arg(u->nombre));
    } else {
        if (!Dialogos::confirmar(this, QStringLiteral("¿Reactivar a %1?").arg(u->nombre),
                                 QStringLiteral("Podrá iniciar sesión de nuevo con su correo y contraseña."), QStringLiteral("Reactivar")))
            return;
        u->activo = true;
        m_aviso->mostrar(AvisoEnLinea::Exito, QStringLiteral("%1 fue reactivado.").arg(u->nombre));
    }
    recargar();
}
