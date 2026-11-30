#include "PantallaMisDatos.h"
#include "ui/CamposCuenta.h"
#include "ui/Componentes.h"
#include "demo/DatosDemo.h"
#include <QBoxLayout>
#include <QScrollArea>

PantallaMisDatos::PantallaMisDatos(QWidget *padre) : QWidget(padre)
{
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(16);
    col->addWidget(new EncabezadoPagina(QStringLiteral("Mis datos"),
                                        QStringLiteral("Mantén al día tu información de contacto y tu dirección de entrega."), this));

    auto *lienzo = new QWidget;
    auto *l = new QVBoxLayout(lienzo);
    l->setContentsMargins(0, 0, 8, 0);
    l->setSpacing(16);

    auto tarjeta = [&](const QString &titulo, const QString &ayuda, QWidget *campos) {
        auto *t = new Tarjeta(lienzo, 22, 12);
        t->setMaximumWidth(860);
        t->contenido()->addWidget(crearEtiqueta(titulo, "seccion", t));
        if (!ayuda.isEmpty()) {
            auto *a = crearEtiqueta(ayuda, "muyTenue", t);
            a->setWordWrap(true);
            t->contenido()->addWidget(a);
        }
        t->contenido()->addWidget(campos);
        // Centrada con márgenes elásticos (la alineación recortaría su altura real).
        auto *centro = new QHBoxLayout;
        centro->addStretch(1);
        centro->addWidget(t, 100);
        centro->addStretch(1);
        l->addLayout(centro);
        return t;
    };
    m_contacto = new CamposContacto;
    m_direccion = new CamposDireccion;
    tarjeta(QStringLiteral("Datos de contacto"), QStringLiteral("Tu correo es también tu usuario para iniciar sesión."), m_contacto);
    tarjeta(QStringLiteral("Dirección registrada"), QStringLiteral("Se propone por defecto en tus pedidos a domicilio."), m_direccion);

    auto *seguridad = new QWidget;
    auto *s = new QVBoxLayout(seguridad);
    s->setContentsMargins(0, 0, 0, 0);
    s->setSpacing(12);
    m_actual = new CampoContrasena;
    m_actual->setPlaceholderText(QStringLiteral("Solo si vas a cambiarla"));
    m_filaActual = new FilaCampo(QStringLiteral("Contraseña actual"), m_actual, QString(), seguridad);
    m_filaActual->setMaximumWidth(420);
    s->addWidget(m_filaActual);
    m_nueva = new CamposNuevaContrasena(true, seguridad);
    s->addWidget(m_nueva);
    tarjeta(QStringLiteral("Cambiar contraseña"), QStringLiteral("Opcional, pero recomendable. Deja los campos vacíos para conservar tu contraseña."), seguridad);
    l->addStretch(1);
    col->addWidget(envolverEnScroll(lienzo, this), 1);

    auto *pie = new QHBoxLayout;
    m_aviso = new AvisoEnLinea(this);
    pie->addWidget(m_aviso, 1);
    auto *descartar = crearBoton(QStringLiteral("Descartar cambios"), TipoBoton::Secundario, QString(), this);
    m_guardar = crearBoton(QStringLiteral("Guardar cambios"), TipoBoton::Primario, QStringLiteral("check"), this);
    // Botones de tamaño natural, alineados a la derecha aunque no haya mensaje visible.
    descartar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_guardar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_guardar->setMinimumHeight(42);
    descartar->setMinimumHeight(42);
    pie->addStretch(0);
    pie->addWidget(descartar, 0, Qt::AlignBottom);
    pie->addWidget(m_guardar, 0, Qt::AlignBottom);
    col->addLayout(pie);

    connect(descartar, &QPushButton::clicked, this, [this] { cargar(m_original); });
    connect(m_guardar, &QPushButton::clicked, this, &PantallaMisDatos::guardar);
}

void PantallaMisDatos::cargar(const UsuarioVista &usuario)
{
    m_original = usuario;
    m_contacto->setValores(usuario.nombre, usuario.correo, usuario.telefono);
    m_direccion->setDireccion(usuario.direccion);
    m_actual->clear();
    m_filaActual->limpiarError();
    m_nueva->limpiar();
    m_aviso->ocultar();
}

void PantallaMisDatos::guardar()
{
    m_aviso->ocultar();
    m_filaActual->limpiarError();
    const bool claveOk = m_nueva->validar();
    const bool direccionOk = m_direccion->validar();
    const bool contactoOk = m_contacto->validar();
    if (!contactoOk || !direccionOk || !claveOk) {
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("Revisa los campos marcados en rojo."));
        return;
    }
    const bool cambiaClave = m_nueva->quiereCambiar();
    if (cambiaClave && m_actual->text().isEmpty()) {
        m_filaActual->setError(QStringLiteral("Escribe tu contraseña actual para poder cambiarla."));
        m_actual->setFocus();
        return;
    }
    if (cambiaClave && m_actual->text() == m_nueva->contrasena()) {
        m_nueva->limpiar();
        m_aviso->mostrar(AvisoEnLinea::Error, QStringLiteral("La nueva contraseña debe ser distinta de la actual."));
        return;
    }
    UsuarioVista nuevo = m_original;
    nuevo.nombre = m_contacto->nombre();
    nuevo.correo = m_contacto->correo();
    nuevo.telefono = m_contacto->telefono();
    nuevo.direccion = m_direccion->direccion();
    const bool sinCambios = nuevo.nombre == m_original.nombre && nuevo.correo == m_original.correo
                         && nuevo.telefono == m_original.telefono && nuevo.direccion == m_original.direccion;
    if (sinCambios && !cambiaClave) {
        m_aviso->mostrar(AvisoEnLinea::Info, QStringLiteral("No hay cambios por guardar."));
        return;
    }
    // Vista previa: se actualiza la cuenta de ejemplo en memoria.
    DatosDemo::instancia().cliente() = nuevo;
    cargar(nuevo);
    m_aviso->mostrar(AvisoEnLinea::Exito, cambiaClave ? QStringLiteral("Tus datos y tu contraseña se actualizaron.")
                                                      : QStringLiteral("Tus datos se actualizaron."));
    emit datosGuardados(nuevo);
}
