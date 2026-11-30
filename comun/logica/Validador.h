#pragma once
#include <QString>
#include "modelo/Dinero.h"

// Reglas de validación compartidas. La interfaz las usa para orientar al
// usuario y los servicios las vuelven a aplicar antes de escribir en la BD.
// Cada función devuelve un mensaje vacío cuando el dato es válido.
namespace Validador {

constexpr int NOMBRE_MAX = 80;
constexpr int CORREO_MAX = 120;
constexpr int CONTRASENA_MIN = 8;
constexpr int CONTRASENA_MAX = 64;
constexpr int CALLE_MIN = 5;
constexpr int CALLE_MAX = 120;
constexpr int COLONIA_MIN = 3;
constexpr int COLONIA_MAX = 80;
constexpr int REFERENCIAS_MAX = 150;
constexpr int CATEGORIA_MAX = 40;
constexpr int PLATILLO_MAX = 60;
constexpr int EXTRA_MAX = 40;
constexpr int DESCRIPCION_MAX = 250;
constexpr int VEHICULO_MIN = 3;
constexpr int VEHICULO_MAX = 60;
constexpr int MOTIVO_MAX = 200;
constexpr Centavos PRECIO_MAXIMO = 999999;   // $9,999.99

QString normalizarEspacios(const QString &texto);
QString normalizarCorreo(const QString &texto);

QString nombrePersona(const QString &texto);
QString correo(const QString &texto);
QString telefono(const QString &texto);
QString contrasenaNueva(const QString &contrasena, const QString &confirmacion);
QString calleNumero(const QString &texto);
QString colonia(const QString &texto);
QString codigoPostal(const QString &texto);
QString referencias(const QString &texto);
QString notas(const QString &texto);
QString vehiculo(const QString &texto);
QString motivo(const QString &texto);

QString nombreCatalogo(const QString &texto, int maximo, const QString &queEs);
QString descripcion(const QString &texto);
// Convierte "45" o "45.5" o "45.50" a centavos. permitirCero solo para extras.
QString precio(const QString &texto, bool permitirCero, Centavos *salida);
QString tiempoPreparacion(int minutos);
bool folioValido(const QString &texto);

}
