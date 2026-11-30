#include "CamposCuenta.h"
#include "Componentes.h"
#include "logica/Validador.h"
#include <QGridLayout>
#include <QLineEdit>
#include <QRegularExpressionValidator>

namespace {

QLineEdit *campoTexto(const QString &ejemplo, int maximo, QWidget *padre)
{
    auto *c = new QLineEdit(padre);
    c->setPlaceholderText(ejemplo);
    c->setMaxLength(maximo);
    return c;
}

QLineEdit *campoDigitos(const QString &ejemplo, int digitos, QWidget *padre)
{
    auto *c = campoTexto(ejemplo, digitos, padre);
    c->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("\\d{0,%1}").arg(digitos)), c));
    c->setInputMethodHints(Qt::ImhDigitsOnly);
    return c;
}

// Asigna el mensaje a la fila; devuelve true si es válido. Enfoca el primero inválido.
bool revisar(FilaCampo *fila, const QString &error, QWidget *&primero)
{
    fila->setError(error);
    if (!error.isEmpty() && !primero) primero = fila->campo();
    return error.isEmpty();
}

QGridLayout *rejilla(QWidget *w)
{
    auto *g = new QGridLayout(w);
    g->setContentsMargins(0, 0, 0, 0);
    g->setHorizontalSpacing(16);
    g->setVerticalSpacing(12);
    g->setColumnStretch(0, 1);
    g->setColumnStretch(1, 1);
    return g;
}

}

// ----------------------------------------------------------------- Contacto
CamposContacto::CamposContacto(QWidget *padre) : QWidget(padre)
{
    m_nombre = campoTexto(QStringLiteral("Nombre y apellidos"), Validador::NOMBRE_MAX, this);
    m_correo = campoTexto(QStringLiteral("nombre@correo.com"), Validador::CORREO_MAX, this);
    m_telefono = campoDigitos(QStringLiteral("10 dígitos"), 10, this);
    m_filaNombre = new FilaCampo(QStringLiteral("Nombre completo"), m_nombre,
                                 QStringLiteral("Letras, espacios, acentos, ñ y apóstrofes."), this);
    m_filaCorreo = new FilaCampo(QStringLiteral("Correo electrónico"), m_correo, QString(), this);
    m_filaTelefono = new FilaCampo(QStringLiteral("Teléfono"), m_telefono,
                                   QStringLiteral("Exactamente 10 dígitos."), this);
    auto *g = rejilla(this);
    g->addWidget(m_filaNombre, 0, 0, 1, 2);
    g->addWidget(m_filaCorreo, 1, 0, Qt::AlignTop);
    g->addWidget(m_filaTelefono, 1, 1, Qt::AlignTop);
}

bool CamposContacto::validar()
{
    QWidget *primero = nullptr;
    bool ok = revisar(m_filaNombre, Validador::nombrePersona(m_nombre->text()), primero);
    ok &= revisar(m_filaCorreo, Validador::correo(m_correo->text()), primero);
    ok &= revisar(m_filaTelefono, Validador::telefono(m_telefono->text()), primero);
    if (primero) primero->setFocus();
    return ok;
}

void CamposContacto::limpiarErrores()
{
    m_filaNombre->limpiarError();
    m_filaCorreo->limpiarError();
    m_filaTelefono->limpiarError();
}

void CamposContacto::setValores(const QString &nombre, const QString &correo, const QString &telefono)
{
    m_nombre->setText(nombre);
    m_correo->setText(correo);
    m_telefono->setText(telefono);
    limpiarErrores();
}

QString CamposContacto::nombre() const { return Validador::normalizarEspacios(m_nombre->text()); }
QString CamposContacto::correo() const { return Validador::normalizarCorreo(m_correo->text()); }
QString CamposContacto::telefono() const { return m_telefono->text().trimmed(); }

void CamposContacto::setErrorCorreo(const QString &mensaje)
{
    m_filaCorreo->setError(mensaje);
    if (!mensaje.isEmpty()) m_correo->setFocus();
}

// ---------------------------------------------------------------- Dirección
CamposDireccion::CamposDireccion(QWidget *padre) : QWidget(padre)
{
    m_calle = campoTexto(QStringLiteral("Calle, número exterior e interior"), Validador::CALLE_MAX, this);
    m_colonia = campoTexto(QStringLiteral("Colonia"), Validador::COLONIA_MAX, this);
    m_cp = campoDigitos(QStringLiteral("5 dígitos"), 5, this);
    m_referencias = campoTexto(QStringLiteral("Entre calles, color de fachada… (opcional)"), Validador::REFERENCIAS_MAX, this);
    m_filaCalle = new FilaCampo(QStringLiteral("Calle y número"), m_calle, QString(), this);
    m_filaColonia = new FilaCampo(QStringLiteral("Colonia"), m_colonia, QString(), this);
    m_filaCp = new FilaCampo(QStringLiteral("Código postal"), m_cp, QString(), this);
    m_filaReferencias = new FilaCampo(QStringLiteral("Referencias"), m_referencias,
                                      QStringLiteral("Opcional. Ayudan al repartidor a encontrarte."), this);
    auto *g = rejilla(this);
    g->addWidget(m_filaCalle, 0, 0, 1, 2);
    g->addWidget(m_filaColonia, 1, 0, Qt::AlignTop);
    g->addWidget(m_filaCp, 1, 1, Qt::AlignTop);
    g->addWidget(m_filaReferencias, 2, 0, 1, 2);
}

bool CamposDireccion::validar()
{
    QWidget *primero = nullptr;
    bool ok = revisar(m_filaCalle, Validador::calleNumero(m_calle->text()), primero);
    ok &= revisar(m_filaColonia, Validador::colonia(m_colonia->text()), primero);
    ok &= revisar(m_filaCp, Validador::codigoPostal(m_cp->text()), primero);
    ok &= revisar(m_filaReferencias, Validador::referencias(m_referencias->text()), primero);
    if (primero) primero->setFocus();
    return ok;
}

void CamposDireccion::limpiarErrores()
{
    m_filaCalle->limpiarError();
    m_filaColonia->limpiarError();
    m_filaCp->limpiarError();
    m_filaReferencias->limpiarError();
}

void CamposDireccion::setDireccion(const Direccion &d)
{
    m_calle->setText(d.calleNumero);
    m_colonia->setText(d.colonia);
    m_cp->setText(d.codigoPostal);
    m_referencias->setText(d.referencias);
    limpiarErrores();
}

Direccion CamposDireccion::direccion() const
{
    return { Validador::normalizarEspacios(m_calle->text()), Validador::normalizarEspacios(m_colonia->text()),
             m_cp->text().trimmed(), Validador::normalizarEspacios(m_referencias->text()) };
}

// --------------------------------------------------------------- Contraseña
CamposNuevaContrasena::CamposNuevaContrasena(bool opcional, QWidget *padre) : QWidget(padre), m_opcional(opcional)
{
    m_nueva = new CampoContrasena(this);
    m_confirmar = new CampoContrasena(this);
    m_nueva->setPlaceholderText(opcional ? QStringLiteral("Déjala vacía para conservarla") : QStringLiteral("Mínimo 8 caracteres"));
    m_confirmar->setPlaceholderText(QStringLiteral("Escríbela de nuevo"));
    m_filaNueva = new FilaCampo(opcional ? QStringLiteral("Nueva contraseña") : QStringLiteral("Contraseña"), m_nueva,
                                QStringLiteral("8 a 64 caracteres, con mayúscula, minúscula y número; sin espacios."), this);
    m_filaConfirmar = new FilaCampo(QStringLiteral("Confirmar contraseña"), m_confirmar, QString(), this);
    auto *g = rejilla(this);
    g->addWidget(m_filaNueva, 0, 0, Qt::AlignTop);
    g->addWidget(m_filaConfirmar, 0, 1);
    g->setAlignment(m_filaConfirmar, Qt::AlignTop);
}

bool CamposNuevaContrasena::quiereCambiar() const
{
    return !m_nueva->text().isEmpty() || !m_confirmar->text().isEmpty();
}

bool CamposNuevaContrasena::validar()
{
    m_filaNueva->limpiarError();
    m_filaConfirmar->limpiarError();
    if (m_opcional && !quiereCambiar()) return true;
    const QString error = Validador::contrasenaNueva(m_nueva->text(), m_confirmar->text());
    if (error.isEmpty()) return true;
    if (m_nueva->text() == m_confirmar->text() || m_nueva->text().isEmpty() || error != QStringLiteral("Las contraseñas no coinciden.")) {
        m_filaNueva->setError(error);
        m_nueva->setFocus();
    } else {
        m_filaConfirmar->setError(error);
        m_confirmar->setFocus();
    }
    return false;
}

void CamposNuevaContrasena::limpiar()
{
    m_nueva->clear();
    m_confirmar->clear();
    m_filaNueva->limpiarError();
    m_filaConfirmar->limpiarError();
}

QString CamposNuevaContrasena::contrasena() const { return m_nueva->text(); }
