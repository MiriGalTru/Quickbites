#include "LogoQuickBites.h"
#include "Tema.h"
#include <QLabel>
#include <QPainter>
#include <QPainterPath>

LogoQuickBites::LogoQuickBites(int lado, QWidget *padre) : QWidget(padre), m_lado(lado)
{
    setFixedSize(lado, lado);
    setAccessibleName(QStringLiteral("Logotipo de QuickBites"));
}

// Logotipo proporcionado por el propietario (recursos/marca/logo.png, fondo
// transparente). Se dibuja sobre una placa crema redondeada para conservar el
// contraste tanto en la barra oscura como sobre el degradado rojo.
void LogoQuickBites::dibujar(QPainter &p, const QRectF &zona)
{
    static const QImage imagen(QStringLiteral(":/marca/logo.png"));
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    const qreal s = zona.width();
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0xFF, 0xF8, 0xF0));
    p.drawRoundedRect(zona, s * 0.26, s * 0.26);
    if (!imagen.isNull()) {
        // Margen interior del 9 % y proporción original de la imagen.
        const QRectF interior = zona.adjusted(s * 0.09, s * 0.09, -s * 0.09, -s * 0.09);
        QSizeF tam = QSizeF(imagen.size()).scaled(interior.size(), Qt::KeepAspectRatio);
        const QRectF destino(interior.center() - QPointF(tam.width() / 2, tam.height() / 2), tam);
        p.drawImage(destino, imagen);
    }
    p.restore();
}

void LogoQuickBites::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    dibujar(p, QRectF(0, 0, m_lado, m_lado));
}

QPixmap LogoQuickBites::pixmap(int lado)
{
    QPixmap pm(lado, lado);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    dibujar(p, QRectF(0, 0, lado, lado));
    return pm;
}

QIcon LogoQuickBites::iconoVentana()
{
    QIcon icono;
    for (int lado : {16, 24, 32, 48, 64, 128, 256}) icono.addPixmap(pixmap(lado));
    return icono;
}

QLabel *LogoQuickBites::marcaTexto(int puntos, bool sobreOscuro, QWidget *padre)
{
    auto *l = new QLabel(padre);
    l->setTextFormat(Qt::RichText);
    l->setText(QStringLiteral("<span style='font-size:%1pt; font-weight:800; color:%2;'>Quick</span>"
                              "<span style='font-size:%1pt; font-weight:800; color:%3;'>Bites</span>")
                   .arg(puntos)
                   .arg(sobreOscuro ? QStringLiteral("#FFFFFF") : QString::fromLatin1(Paleta::Tinta))
                   .arg(QString::fromLatin1(sobreOscuro ? Paleta::Amarillo : Paleta::Naranja)));
    l->setAccessibleName(QStringLiteral("QuickBites"));
    return l;
}
