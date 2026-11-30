#pragma once
#include <QColor>
#include <QString>

class QApplication;

// Paleta QuickBites: rojo chile, naranja y amarillo mostaza sobre una base
// crema cálida. Los tres colores de marca se reservan para acciones,
// estados y acentos; la mayor parte de la superficie queda neutra.
namespace Paleta {
inline constexpr const char *Rojo          = "#C8372D";   // acción principal y marca
inline constexpr const char *RojoOscuro    = "#A22A22";
inline constexpr const char *RojoSuave     = "#FBE6E2";
inline constexpr const char *Naranja       = "#E8702A";   // foco, realces y degradado de marca
inline constexpr const char *NaranjaSuave  = "#FDEBDD";
inline constexpr const char *Amarillo      = "#F2B134";   // insignias y avisos
inline constexpr const char *AmarilloSuave = "#FDF3D7";
inline constexpr const char *Tinta         = "#2A1F1B";   // texto principal
inline constexpr const char *Texto2        = "#6B5B53";
inline constexpr const char *Texto3        = "#9A8A80";
inline constexpr const char *Fondo         = "#FAF5EE";
inline constexpr const char *Superficie    = "#FFFFFF";
inline constexpr const char *Superficie2   = "#F5EDE3";
inline constexpr const char *Borde         = "#E8DCCF";
inline constexpr const char *BordeFuerte   = "#D6C5B4";
inline constexpr const char *Barra         = "#2B1B17";   // barra lateral espresso
inline constexpr const char *BarraHover    = "#3D2822";
inline constexpr const char *BarraTexto    = "#F6EADF";
inline constexpr const char *BarraTexto2   = "#BBA595";
inline constexpr const char *Exito         = "#2E7D4F";
inline constexpr const char *ExitoSuave    = "#E2F2E8";
inline constexpr const char *Info          = "#2F6690";
inline constexpr const char *InfoSuave     = "#E3EDF6";
inline constexpr const char *Error         = "#B3261E";
inline constexpr const char *ErrorSuave    = "#FAE2DF";
inline constexpr const char *Gris          = "#7D706A";
inline constexpr const char *GrisSuave     = "#EFE9E4";

QColor color(const char *hex);
}

namespace Tema {
void aplicar(QApplication &app);
QString hojaDeEstilo();
}
