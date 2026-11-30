#include "Iconos.h"
#include "Tema.h"
#include <QFile>
#include <QHash>
#include <QImage>
#include <QPainter>
#include <QSvgRenderer>
#include <QGuiApplication>

namespace {

QByteArray svgOriginal(const QString &nombre)
{
    static QHash<QString, QByteArray> cache;
    const auto it = cache.constFind(nombre);
    if (it != cache.constEnd()) return *it;
    QFile archivo(QStringLiteral(":/iconos/%1.svg").arg(nombre));
    QByteArray datos;
    if (archivo.open(QIODevice::ReadOnly)) datos = archivo.readAll();
    cache.insert(nombre, datos);
    return datos;
}

}

QPixmap Iconos::pixmap(const QString &nombre, const QColor &color, int lado, qreal escala)
{
    if (escala <= 0) escala = qGuiApp ? qGuiApp->devicePixelRatio() : 1.0;
    QByteArray svg = svgOriginal(nombre);
    svg.replace("currentColor", color.name(QColor::HexRgb).toLatin1());
    QSvgRenderer dibujo(svg);
    QImage imagen(QSize(lado, lado) * escala, QImage::Format_ARGB32_Premultiplied);
    imagen.fill(Qt::transparent);
    if (dibujo.isValid()) {
        QPainter pintor(&imagen);
        pintor.setRenderHint(QPainter::Antialiasing);
        dibujo.render(&pintor);
    }
    QPixmap resultado = QPixmap::fromImage(imagen);
    resultado.setDevicePixelRatio(escala);
    return resultado;
}

QIcon Iconos::icono(const QString &nombre, const QColor &color, const QColor &colorActivo)
{
    const QColor activo = colorActivo.isValid() ? colorActivo : color;
    const QColor inactivo = Paleta::color(Paleta::Texto3);
    QIcon resultado;
    for (int lado : {16, 20, 24, 32, 48}) {
        resultado.addPixmap(pixmap(nombre, color, lado, 1.0), QIcon::Normal, QIcon::Off);
        resultado.addPixmap(pixmap(nombre, activo, lado, 1.0), QIcon::Normal, QIcon::On);
        resultado.addPixmap(pixmap(nombre, activo, lado, 1.0), QIcon::Active, QIcon::On);
        resultado.addPixmap(pixmap(nombre, color, lado, 1.0), QIcon::Active, QIcon::Off);
        resultado.addPixmap(pixmap(nombre, inactivo, lado, 1.0), QIcon::Disabled, QIcon::Off);
        resultado.addPixmap(pixmap(nombre, inactivo, lado, 1.0), QIcon::Disabled, QIcon::On);
    }
    return resultado;
}

QIcon Iconos::icono(const QString &nombre)
{
    return icono(nombre, Paleta::color(Paleta::Tinta));
}
