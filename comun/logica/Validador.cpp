#include "Validador.h"
#include "Configuracion.h"
#include <QRegularExpression>

namespace Validador {

QString normalizarEspacios(const QString &texto)
{
    return texto.simplified();
}

QString normalizarCorreo(const QString &texto)
{
    return texto.trimmed().toLower();
}

QString nombrePersona(const QString &texto)
{
    const QString t = normalizarEspacios(texto);
    if (t.isEmpty()) return QStringLiteral("Escribe tu nombre completo.");
    if (t.size() > NOMBRE_MAX) return QStringLiteral("El nombre admite como máximo %1 caracteres.").arg(NOMBRE_MAX);
    static const QRegularExpression permitido(QStringLiteral(u"^[A-Za-zÁÉÍÓÚÜÑáéíóúüñ' ]+$"));
    if (!permitido.match(t).hasMatch())
        return QStringLiteral("El nombre solo puede contener letras, espacios, acentos, ñ y apóstrofes.");
    if (t.count(QRegularExpression(QStringLiteral(u"[A-Za-zÁÉÍÓÚÜÑáéíóúüñ]"))) < 2)
        return QStringLiteral("El nombre debe tener al menos dos letras.");
    return {};
}

QString correo(const QString &texto)
{
    const QString t = normalizarCorreo(texto);
    if (t.isEmpty()) return QStringLiteral("Escribe tu correo electrónico.");
    if (t.size() > CORREO_MAX) return QStringLiteral("El correo admite como máximo %1 caracteres.").arg(CORREO_MAX);
    static const QRegularExpression formato(QStringLiteral("^[a-z0-9._%+-]+@[a-z0-9-]+(\\.[a-z0-9-]+)*\\.[a-z]{2,}$"));
    if (!formato.match(t).hasMatch() || t.contains(QStringLiteral("..")))
        return QStringLiteral("Escribe un correo con formato válido, por ejemplo nombre@dominio.com.");
    return {};
}

QString telefono(const QString &texto)
{
    const QString t = texto.trimmed();
    if (t.isEmpty()) return QStringLiteral("Escribe un teléfono de contacto.");
    static const QRegularExpression diez(QStringLiteral("^\\d{10}$"));
    if (!diez.match(t).hasMatch()) return QStringLiteral("El teléfono debe tener exactamente 10 dígitos, sin espacios ni guiones.");
    return {};
}

QString contrasenaNueva(const QString &c, const QString &confirmacion)
{
    if (c.isEmpty()) return QStringLiteral("Escribe una contraseña.");
    if (c.size() < CONTRASENA_MIN) return QStringLiteral("La contraseña debe tener al menos %1 caracteres.").arg(CONTRASENA_MIN);
    if (c.size() > CONTRASENA_MAX) return QStringLiteral("La contraseña admite como máximo %1 caracteres.").arg(CONTRASENA_MAX);
    if (c.contains(QRegularExpression(QStringLiteral("\\s")))) return QStringLiteral("La contraseña no puede contener espacios.");
    if (!c.contains(QRegularExpression(QStringLiteral("[A-ZÁÉÍÓÚÑ]")))) return QStringLiteral("La contraseña necesita al menos una letra mayúscula.");
    if (!c.contains(QRegularExpression(QStringLiteral("[a-záéíóúñ]")))) return QStringLiteral("La contraseña necesita al menos una letra minúscula.");
    if (!c.contains(QRegularExpression(QStringLiteral("\\d")))) return QStringLiteral("La contraseña necesita al menos un número.");
    if (c != confirmacion) return QStringLiteral("Las contraseñas no coinciden.");
    return {};
}

static QString longitud(const QString &t, int minimo, int maximo, const QString &campo)
{
    if (t.isEmpty()) return QStringLiteral("Escribe %1.").arg(campo);
    if (t.size() < minimo) return QStringLiteral("Escribe %1 completa (mínimo %2 caracteres).").arg(campo).arg(minimo);
    if (t.size() > maximo) return QStringLiteral("Se admite como máximo %1 caracteres.").arg(maximo);
    return {};
}

QString calleNumero(const QString &texto)
{
    return longitud(normalizarEspacios(texto), CALLE_MIN, CALLE_MAX, QStringLiteral("la calle y el número"));
}

QString colonia(const QString &texto)
{
    return longitud(normalizarEspacios(texto), COLONIA_MIN, COLONIA_MAX, QStringLiteral("la colonia"));
}

QString codigoPostal(const QString &texto)
{
    static const QRegularExpression cinco(QStringLiteral("^\\d{5}$"));
    if (texto.trimmed().isEmpty()) return QStringLiteral("Escribe el código postal.");
    if (!cinco.match(texto.trimmed()).hasMatch()) return QStringLiteral("El código postal debe tener 5 dígitos.");
    return {};
}

QString referencias(const QString &texto)
{
    if (normalizarEspacios(texto).size() > REFERENCIAS_MAX)
        return QStringLiteral("Las referencias admiten como máximo %1 caracteres.").arg(REFERENCIAS_MAX);
    return {};
}

QString notas(const QString &texto)
{
    if (texto.trimmed().size() > Config::NOTAS_MAXIMO)
        return QStringLiteral("Las notas admiten como máximo %1 caracteres.").arg(Config::NOTAS_MAXIMO);
    return {};
}

QString vehiculo(const QString &texto)
{
    const QString t = normalizarEspacios(texto);
    if (t.isEmpty()) return QStringLiteral("Describe el vehículo del repartidor.");
    if (t.size() < VEHICULO_MIN || t.size() > VEHICULO_MAX)
        return QStringLiteral("El vehículo debe tener entre %1 y %2 caracteres.").arg(VEHICULO_MIN).arg(VEHICULO_MAX);
    return {};
}

QString motivo(const QString &texto)
{
    if (texto.trimmed().size() > MOTIVO_MAX)
        return QStringLiteral("El motivo admite como máximo %1 caracteres.").arg(MOTIVO_MAX);
    return {};
}

QString nombreCatalogo(const QString &texto, int maximo, const QString &queEs)
{
    const QString t = normalizarEspacios(texto);
    if (t.isEmpty()) return QStringLiteral("El nombre %1 es obligatorio.").arg(queEs);
    if (t.size() > maximo) return QStringLiteral("El nombre admite como máximo %1 caracteres.").arg(maximo);
    return {};
}

QString descripcion(const QString &texto)
{
    if (normalizarEspacios(texto).size() > DESCRIPCION_MAX)
        return QStringLiteral("La descripción admite como máximo %1 caracteres.").arg(DESCRIPCION_MAX);
    return {};
}

QString precio(const QString &texto, bool permitirCero, Centavos *salida)
{
    const QString t = texto.trimmed();
    if (t.isEmpty()) return QStringLiteral("Escribe el precio.");
    static const QRegularExpression formato(QStringLiteral("^(\\d{1,4})(?:\\.(\\d{1,2}))?$"));
    const auto m = formato.match(t);
    if (!m.hasMatch()) return QStringLiteral("Escribe el precio con números y como máximo 2 decimales (por ejemplo 89.50).");
    QString decimales = m.captured(2);
    while (decimales.size() < 2) decimales.append(QLatin1Char('0'));
    const Centavos valor = m.captured(1).toLongLong() * 100 + decimales.toLongLong();
    if (!permitirCero && valor <= 0) return QStringLiteral("El precio debe ser mayor a cero.");
    if (valor < 0) return QStringLiteral("El precio no puede ser negativo.");
    if (valor > PRECIO_MAXIMO) return QStringLiteral("El precio máximo es %1.").arg(Dinero::formato(PRECIO_MAXIMO));
    if (salida) *salida = valor;
    return {};
}

QString tiempoPreparacion(int minutos)
{
    if (minutos <= 0 || minutos > Config::TIEMPO_PREPARACION_MAXIMO)
        return QStringLiteral("Ingrese un tiempo de preparación válido (1 a %1 minutos).").arg(Config::TIEMPO_PREPARACION_MAXIMO);
    return {};
}

bool folioValido(const QString &texto)
{
    static const QRegularExpression formato(QStringLiteral("^QB-\\d{6}-[A-Z0-9]{4}$"));
    return formato.match(texto.trimmed().toUpper()).hasMatch();
}

}
