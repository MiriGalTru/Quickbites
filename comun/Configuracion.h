#pragma once
#include <QtGlobal>

// Valores de negocio configurables en un solo lugar (RNF-14).
namespace Config {

constexpr int     CANTIDAD_MAXIMA_LINEA      = 20;    // tope de unidades por línea del carrito
constexpr qint64  COSTO_ENVIO_CENTAVOS       = 3500;  // $35.00 MXN a domicilio; para llevar = $0
constexpr int     TASA_IVA                   = 16;    // los precios ya incluyen IVA; se desglosa en el ticket
constexpr int     NOTAS_MAXIMO               = 200;   // caracteres de notas por platillo
constexpr int     INTENTOS_LOGIN             = 3;     // intentos fallidos antes del bloqueo
constexpr int     MINUTOS_BLOQUEO            = 5;     // duración del bloqueo temporal
constexpr int     MINUTOS_INACTIVIDAD        = 15;    // cierre de sesión automático
constexpr int     MINUTOS_ALERTA_ACEPTACION  = 5;     // retraso crítico de un pedido sin aceptar
constexpr int     SEGUNDOS_REFRESCO_COCINA   = 15;    // revisión automática de la lista de comandas
constexpr int     TIEMPO_PREPARACION_MAXIMO  = 180;   // minutos

// Mientras el frontend no está conectado a MySQL las pantallas usan datos
// de ejemplo y lo indican con una franja visible.
constexpr bool    VISTA_PREVIA               = true;

}
