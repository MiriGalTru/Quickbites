#pragma once
#include <QIcon>
#include <QPixmap>
#include <QColor>
#include <QString>

// Iconos de línea propios (recursos/iconos/*.svg) coloreados en tiempo de
// ejecución: un mismo dibujo sirve para la barra oscura y para la superficie clara.
namespace Iconos {

QPixmap pixmap(const QString &nombre, const QColor &color, int lado, qreal escala = 0);

// colorActivo: color en estado marcado o seleccionado (si no es válido, se usa color).
QIcon icono(const QString &nombre, const QColor &color, const QColor &colorActivo = QColor());
QIcon icono(const QString &nombre);   // color de texto principal

}
