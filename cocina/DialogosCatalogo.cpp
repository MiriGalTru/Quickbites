#include "DialogosCatalogo.h"
#include "ui/CamposCuenta.h"
#include "ui/Componentes.h"
#include "ui/Iconos.h"
#include "ui/Tema.h"
#include "logica/Validador.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QGridLayout>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QRegularExpressionValidator>

namespace {

QLineEdit *campoPrecio(QWidget *padre)
{
    auto *c = new QLineEdit(padre);
    c->setPlaceholderText(QStringLiteral("0.00"));
    c->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("^\\d{0,4}(\\.\\d{0,2})?$")), c));
    c->setMaxLength(7);
    c->setMaximumWidth(180);
    return c;
}

QString textoPrecio(Centavos c)
{
    return QStringLiteral("%1.%2").arg(c / 100).arg(c % 100, 2, 10, QLatin1Char('0'));
}

void limitar(QPlainTextEdit *e, int maximo)
{
    QObject::connect(e, &QPlainTextEdit::textChanged, e, [e, maximo] {
        if (e->toPlainText().size() > maximo) {
            const QSignalBlocker b(e);
            e->setPlainText(e->toPlainText().left(maximo));
            e->moveCursor(QTextCursor::End);
        }
    });
}

}

// --------------------------------------------------------------- Categoría
DialogoCategoria::DialogoCategoria(const CategoriaVista *existente, QWidget *padre)
    : DialogoBase(existente ? QStringLiteral("Editar categoría") : QStringLiteral("Nueva categoría"),
                  QStringLiteral("Las categorías activas se muestran en el menú del cliente."), padre, QStringLiteral("categoria"))
{
    setMinimumWidth(460);
    if (existente) m_resultado = *existente;
    m_nombre = new QLineEdit(m_resultado.nombre, this);
    m_nombre->setMaxLength(Validador::CATEGORIA_MAX);
    m_nombre->setPlaceholderText(QStringLiteral("Ej. Ensaladas"));
    m_filaNombre = new FilaCampo(QStringLiteral("Nombre"), m_nombre, QStringLiteral("Único; máximo %1 caracteres.").arg(Validador::CATEGORIA_MAX), this);
    cuerpo()->addWidget(m_filaNombre);
    m_icono = new QComboBox(this);
    const QList<QPair<QString, QString>> iconos = {{QStringLiteral("burger"), QStringLiteral("Hamburguesa")},
                                                   {QStringLiteral("alitas"), QStringLiteral("Alitas")},
                                                   {QStringLiteral("bebida"), QStringLiteral("Bebida")},
                                                   {QStringLiteral("postre"), QStringLiteral("Postre")},
                                                   {QStringLiteral("categoria"), QStringLiteral("Genérico")}};
    for (const auto &par : iconos) m_icono->addItem(Iconos::icono(par.first, Paleta::color(Paleta::Rojo)), par.second, par.first);
    m_icono->setCurrentIndex(qMax(0, m_icono->findData(m_resultado.icono.isEmpty() ? QStringLiteral("categoria") : m_resultado.icono)));
    cuerpo()->addWidget(new FilaCampo(QStringLiteral("Icono en el menú"), m_icono, QString(), this));
    m_activa = new QCheckBox(QStringLiteral("Categoría activa (visible para los clientes)"), this);
    m_activa->setChecked(existente ? existente->activa : true);
    cuerpo()->addWidget(m_activa);
    auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
    auto *guardarB = agregarBoton(QStringLiteral("Guardar"), TipoBoton::Primario, QStringLiteral("check"));
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(guardarB, &QPushButton::clicked, this, &DialogoCategoria::guardar);
}

void DialogoCategoria::guardar()
{
    const QString nombre = Validador::normalizarEspacios(m_nombre->text());
    QString error = Validador::nombreCatalogo(nombre, Validador::CATEGORIA_MAX, QStringLiteral("de la categoría"));
    if (error.isEmpty())
        for (const auto &c : DatosDemo::instancia().categorias(false))
            if (c.id != m_resultado.id && c.nombre.compare(nombre, Qt::CaseInsensitive) == 0)
                error = QStringLiteral("Ya existe una categoría con ese nombre.");
    m_filaNombre->setError(error);
    if (!error.isEmpty()) { m_nombre->setFocus(); return; }
    if (m_resultado.id && m_resultado.activa && !m_activa->isChecked() && m_resultado.platillos > 0 &&
        !Dialogos::confirmar(this, QStringLiteral("¿Desactivar la categoría?"),
                             QStringLiteral("Sus %1 platillos dejarán de mostrarse a los clientes.").arg(m_resultado.platillos),
                             QStringLiteral("Desactivar"), true))
        return;
    m_resultado.nombre = nombre;
    m_resultado.icono = m_icono->currentData().toString();
    m_resultado.activa = m_activa->isChecked();
    accept();
}

// ---------------------------------------------------------------- Platillo
DialogoEdicionPlatillo::DialogoEdicionPlatillo(const PlatilloVista *existente, QWidget *padre)
    : DialogoBase(existente ? QStringLiteral("Editar platillo") : QStringLiteral("Nuevo platillo"),
                  QStringLiteral("Los cambios de precio no alteran los pedidos ya registrados."), padre, QStringLiteral("menu"))
{
    setMinimumWidth(620);
    if (existente) m_resultado = *existente;
    auto *g = new QGridLayout;
    g->setHorizontalSpacing(16);
    g->setVerticalSpacing(12);
    m_nombre = new QLineEdit(m_resultado.nombre, this);
    m_nombre->setMaxLength(Validador::PLATILLO_MAX);
    m_filaNombre = new FilaCampo(QStringLiteral("Nombre"), m_nombre, QStringLiteral("Único dentro de su categoría."), this);
    m_categoria = new QComboBox(this);
    for (const auto &c : DatosDemo::instancia().categorias(false)) {
        if (!c.activa && c.id != m_resultado.categoriaId) continue;
        m_categoria->addItem(Iconos::icono(c.icono, Paleta::color(Paleta::Rojo)),
                             c.activa ? c.nombre : c.nombre + QStringLiteral(" (inactiva)"), c.id);
    }
    if (!existente) m_categoria->setCurrentIndex(-1);
    else m_categoria->setCurrentIndex(m_categoria->findData(m_resultado.categoriaId));
    m_categoria->setPlaceholderText(QStringLiteral("Elige una categoría"));
    m_filaCategoria = new FilaCampo(QStringLiteral("Categoría"), m_categoria, QString(), this);
    m_precio = campoPrecio(this);
    if (existente) m_precio->setText(textoPrecio(m_resultado.precioBase));
    m_filaPrecio = new FilaCampo(QStringLiteral("Precio base (MXN, IVA incluido)"), m_precio, QStringLiteral("Mayor a $0.00, máximo 2 decimales."), this);
    m_disponible = new QCheckBox(QStringLiteral("Disponible hoy"), this);
    m_disponible->setChecked(existente ? existente->disponible : true);
    m_descripcion = new QPlainTextEdit(m_resultado.descripcion, this);
    m_descripcion->setFixedHeight(78);
    m_descripcion->setTabChangesFocus(true);
    limitar(m_descripcion, Validador::DESCRIPCION_MAX);
    m_filaDescripcion = new FilaCampo(QStringLiteral("Descripción (opcional)"), m_descripcion,
                                      QStringLiteral("Máximo %1 caracteres.").arg(Validador::DESCRIPCION_MAX), this);
    g->addWidget(m_filaNombre, 0, 0, Qt::AlignTop);
    g->addWidget(m_filaCategoria, 0, 1, Qt::AlignTop);
    g->addWidget(m_filaDescripcion, 1, 0, 1, 2);
    g->addWidget(m_filaPrecio, 2, 0, Qt::AlignTop);
    g->addWidget(m_disponible, 2, 1, Qt::AlignVCenter);
    cuerpo()->addLayout(g);

    cuerpo()->addWidget(crearEtiqueta(QStringLiteral("Extras que aplican a este platillo"), "etiquetaCampo", this));
    auto *marco = new QFrame(this);
    marco->setObjectName("tarjetaSuave");
    auto *ge = new QGridLayout(marco);
    ge->setContentsMargins(14, 10, 14, 10);
    ge->setHorizontalSpacing(18);
    ge->setVerticalSpacing(6);
    const auto extras = DatosDemo::instancia().extras();
    for (int i = 0; i < extras.size(); ++i) {
        const auto &e = extras[i];
        auto *c = new QCheckBox(QStringLiteral("%1  (%2)").arg(e.nombre, Dinero::formato(e.precio, false)), marco);
        c->setChecked(m_resultado.extras.contains(e.id));
        if (!e.disponible) c->setToolTip(QStringLiteral("Agotado por ahora; puede asociarse de todos modos."));
        ge->addWidget(c, i / 2, i % 2);
        m_extras.append({c, e.id});
    }
    cuerpo()->addWidget(marco);

    auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
    auto *guardarB = agregarBoton(QStringLiteral("Guardar platillo"), TipoBoton::Primario, QStringLiteral("check"));
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(guardarB, &QPushButton::clicked, this, &DialogoEdicionPlatillo::guardar);
}

void DialogoEdicionPlatillo::guardar()
{
    QWidget *primero = nullptr;
    auto marcar = [&](FilaCampo *f, const QString &e) { f->setError(e); if (!e.isEmpty() && !primero) primero = f->campo(); };
    const QString nombre = Validador::normalizarEspacios(m_nombre->text());
    const int categoria = m_categoria->currentData().toInt();
    QString errorNombre = Validador::nombreCatalogo(nombre, Validador::PLATILLO_MAX, QStringLiteral("del platillo"));
    if (errorNombre.isEmpty())
        for (const auto &p : DatosDemo::instancia().platillos(categoria))
            if (p.id != m_resultado.id && p.nombre.compare(nombre, Qt::CaseInsensitive) == 0)
                errorNombre = QStringLiteral("Ya existe un platillo con ese nombre en la categoría.");
    marcar(m_filaNombre, errorNombre);
    QString errorCategoria;
    if (m_categoria->currentIndex() < 0) errorCategoria = QStringLiteral("Elige la categoría del platillo.");
    else if (m_categoria->currentText().endsWith(QStringLiteral("(inactiva)"))) errorCategoria = QStringLiteral("La categoría debe estar activa.");
    marcar(m_filaCategoria, errorCategoria);
    marcar(m_filaDescripcion, Validador::descripcion(m_descripcion->toPlainText()));
    Centavos precio = 0;
    marcar(m_filaPrecio, Validador::precio(m_precio->text(), false, &precio));
    if (primero) { aviso()->mostrar(AvisoEnLinea::Error, QStringLiteral("Revisa los campos marcados.")); primero->setFocus(); return; }
    m_resultado.nombre = nombre;
    m_resultado.categoriaId = categoria;
    m_resultado.descripcion = Validador::normalizarEspacios(m_descripcion->toPlainText());
    m_resultado.precioBase = precio;
    m_resultado.disponible = m_disponible->isChecked();
    m_resultado.extras.clear();
    for (const auto &par : m_extras) if (par.first->isChecked()) m_resultado.extras << par.second;
    accept();
}

// ------------------------------------------------------------------- Extra
DialogoExtra::DialogoExtra(const ExtraVista *existente, QWidget *padre)
    : DialogoBase(existente ? QStringLiteral("Editar extra") : QStringLiteral("Nuevo extra"),
                  QStringLiteral("Ingrediente adicional que el cliente puede sumar a un platillo."), padre, QStringLiteral("agregar"))
{
    setMinimumWidth(460);
    if (existente) m_resultado = *existente;
    m_nombre = new QLineEdit(m_resultado.nombre, this);
    m_nombre->setMaxLength(Validador::EXTRA_MAX);
    m_filaNombre = new FilaCampo(QStringLiteral("Nombre"), m_nombre, QStringLiteral("Único; máximo %1 caracteres.").arg(Validador::EXTRA_MAX), this);
    m_precio = campoPrecio(this);
    if (existente) m_precio->setText(textoPrecio(m_resultado.precio));
    m_filaPrecio = new FilaCampo(QStringLiteral("Precio (MXN)"), m_precio, QStringLiteral("$0.00 o más, máximo 2 decimales."), this);
    m_disponible = new QCheckBox(QStringLiteral("Disponible hoy"), this);
    m_disponible->setChecked(existente ? existente->disponible : true);
    cuerpo()->addWidget(m_filaNombre);
    cuerpo()->addWidget(m_filaPrecio);
    cuerpo()->addWidget(m_disponible);
    auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
    auto *guardarB = agregarBoton(QStringLiteral("Guardar"), TipoBoton::Primario, QStringLiteral("check"));
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(guardarB, &QPushButton::clicked, this, &DialogoExtra::guardar);
}

void DialogoExtra::guardar()
{
    const QString nombre = Validador::normalizarEspacios(m_nombre->text());
    QString error = Validador::nombreCatalogo(nombre, Validador::EXTRA_MAX, QStringLiteral("del extra"));
    if (error.isEmpty())
        for (const auto &e : DatosDemo::instancia().extras())
            if (e.id != m_resultado.id && e.nombre.compare(nombre, Qt::CaseInsensitive) == 0)
                error = QStringLiteral("Ya existe un extra con ese nombre.");
    m_filaNombre->setError(error);
    Centavos precio = 0;
    const QString errorPrecio = Validador::precio(m_precio->text(), true, &precio);
    m_filaPrecio->setError(errorPrecio);
    if (!error.isEmpty()) { m_nombre->setFocus(); return; }
    if (!errorPrecio.isEmpty()) { m_precio->setFocus(); return; }
    m_resultado.nombre = nombre;
    m_resultado.precio = precio;
    m_resultado.disponible = m_disponible->isChecked();
    accept();
}

// ---------------------------------------------------------------- Personal
DialogoPersonal::DialogoPersonal(const UsuarioVista *existente, int idSesion, QWidget *padre)
    : DialogoBase(existente ? QStringLiteral("Editar integrante") : QStringLiteral("Nuevo integrante del personal"),
                  existente ? QStringLiteral("Deja la contraseña vacía para conservarla.")
                            : QStringLiteral("Las cuentas del personal no se auto-registran; las crea Administración."),
                  padre, QStringLiteral("personal")),
      m_edicion(existente != nullptr)
{
    setMinimumWidth(640);
    if (existente) m_resultado = *existente;
    m_rol = new QComboBox(this);
    m_rol->addItem(Iconos::icono(QStringLiteral("cocina"), Paleta::color(Paleta::Rojo)), textoRol(Rol::AdministradorCocina), int(Rol::AdministradorCocina));
    m_rol->addItem(Iconos::icono(QStringLiteral("moto"), Paleta::color(Paleta::Rojo)), textoRol(Rol::Repartidor), int(Rol::Repartidor));
    m_rol->setCurrentIndex(existente ? m_rol->findData(int(existente->rol)) : 0);
    if (existente && existente->id == idSesion) {
        m_rol->setEnabled(false);
        m_rol->setToolTip(QStringLiteral("No puedes cambiar el rol de tu propia cuenta."));
    }
    auto *filaRol = new FilaCampo(QStringLiteral("Rol"), m_rol, QString(), this);
    filaRol->setMaximumWidth(300);
    cuerpo()->addWidget(filaRol);
    m_contacto = new CamposContacto(this);
    m_contacto->setValores(m_resultado.nombre, m_resultado.correo, m_resultado.telefono);
    cuerpo()->addWidget(m_contacto);
    m_vehiculo = new QLineEdit(m_resultado.vehiculo, this);
    m_vehiculo->setMaxLength(Validador::VEHICULO_MAX);
    m_vehiculo->setPlaceholderText(QStringLiteral("Ej. Motocicleta roja · placas 12-ABC-3"));
    m_filaVehiculo = new FilaCampo(QStringLiteral("Vehículo"), m_vehiculo, QStringLiteral("El cliente lo verá al rastrear su pedido."), this);
    cuerpo()->addWidget(m_filaVehiculo);
    m_contrasena = new CamposNuevaContrasena(m_edicion, this);
    cuerpo()->addWidget(m_contrasena);
    auto *cancelar = agregarBoton(QStringLiteral("Cancelar"));
    auto *guardarB = agregarBoton(m_edicion ? QStringLiteral("Guardar cambios") : QStringLiteral("Crear cuenta"),
                                  TipoBoton::Primario, QStringLiteral("check"));
    connect(cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(guardarB, &QPushButton::clicked, this, &DialogoPersonal::guardar);
    connect(m_rol, &QComboBox::currentIndexChanged, this, &DialogoPersonal::actualizarRol);
    actualizarRol();
}

void DialogoPersonal::actualizarRol()
{
    const bool repartidor = static_cast<Rol>(m_rol->currentData().toInt()) == Rol::Repartidor;
    m_filaVehiculo->setVisible(repartidor);
    adjustSize();
}

void DialogoPersonal::guardar()
{
    const Rol rol = static_cast<Rol>(m_rol->currentData().toInt());
    const bool claveOk = m_contrasena->validar();
    bool vehiculoOk = true;
    if (rol == Rol::Repartidor) {
        const QString e = Validador::vehiculo(m_vehiculo->text());
        m_filaVehiculo->setError(e);
        vehiculoOk = e.isEmpty();
    }
    const bool contactoOk = m_contacto->validar();
    if (!contactoOk || !vehiculoOk || !claveOk) {
        aviso()->mostrar(AvisoEnLinea::Error, QStringLiteral("Revisa los campos marcados."));
        return;
    }
    const QString correo = m_contacto->correo();
    bool duplicado = correo == DatosDemo::instancia().cliente().correo;
    for (const auto &u : DatosDemo::instancia().personal())
        if (u.id != m_resultado.id && u.correo == correo) duplicado = true;
    if (duplicado) {
        m_contacto->setErrorCorreo(QStringLiteral("Ya existe una cuenta con este correo."));
        return;
    }
    m_resultado.rol = rol;
    m_resultado.nombre = m_contacto->nombre();
    m_resultado.correo = correo;
    m_resultado.telefono = m_contacto->telefono();
    m_resultado.vehiculo = rol == Rol::Repartidor ? Validador::normalizarEspacios(m_vehiculo->text()) : QString();
    if (!m_edicion) m_resultado.activo = true;
    accept();
}
