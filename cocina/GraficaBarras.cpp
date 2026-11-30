#include "GraficaBarras.h"
#include "ui/Tema.h"
#include <QPainter>
#include <QPainterPath>
#include <algorithm>

GraficaBarras::GraficaBarras(Orientacion orientacion, QWidget *padre) : QWidget(padre), m_orientacion(orientacion)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void GraficaBarras::setDatos(const QList<QPair<QString, double>> &datos, const QString &unidad)
{
    m_datos = datos;
    m_unidad = unidad;
    QStringList partes;
    for (const auto &d : datos) partes << QStringLiteral("%1: %2 %3").arg(d.first).arg(d.second).arg(unidad);
    setAccessibleDescription(partes.join(QStringLiteral("; ")));
    updateGeometry();
    update();
}

QSize GraficaBarras::minimumSizeHint() const
{
    return m_orientacion == Horizontal ? QSize(280, qMax(120, int(m_datos.size()) * 24)) : QSize(280, 220);
}

void GraficaBarras::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    if (m_datos.isEmpty()) {
        p.setPen(Paleta::color(Paleta::Texto3));
        p.drawText(rect(), Qt::AlignCenter, QStringLiteral("Sin datos en el periodo"));
        return;
    }
    double maximo = 0;
    for (const auto &d : m_datos) maximo = std::max(maximo, d.second);
    if (maximo <= 0) maximo = 1;
    const QColor rojo = Paleta::color(Paleta::Rojo), naranja = Paleta::color(Paleta::Naranja);
    QFont f = font();
    f.setPointSizeF(9);
    p.setFont(f);
    const QFontMetrics fm(f);

    if (m_orientacion == Horizontal) {
        int anchoEtiqueta = 0;
        for (const auto &d : m_datos) anchoEtiqueta = std::max(anchoEtiqueta, fm.horizontalAdvance(d.first));
        anchoEtiqueta = std::min(anchoEtiqueta + 12, width() / 2);
        const int anchoValor = fm.horizontalAdvance(QStringLiteral("0000 ") + m_unidad) + 8;
        const double alto = double(height()) / m_datos.size();
        const double barra = std::min(22.0, alto * 0.62);
        for (int i = 0; i < m_datos.size(); ++i) {
            const double y = i * alto + (alto - barra) / 2;
            p.setPen(Paleta::color(Paleta::Tinta));
            p.drawText(QRectF(0, i * alto, anchoEtiqueta - 10, alto), Qt::AlignRight | Qt::AlignVCenter,
                       fm.elidedText(m_datos[i].first, Qt::ElideRight, anchoEtiqueta - 10));
            const double disponible = width() - anchoEtiqueta - anchoValor;
            const double largo = std::max(4.0, disponible * m_datos[i].second / maximo);
            QLinearGradient g(anchoEtiqueta, 0, anchoEtiqueta + largo, 0);
            g.setColorAt(0, rojo);
            g.setColorAt(1, naranja);
            QPainterPath forma;
            forma.addRoundedRect(QRectF(anchoEtiqueta, y, largo, barra), 6, 6);
            p.fillPath(forma, g);
            p.setPen(Paleta::color(Paleta::Texto2));
            p.drawText(QRectF(anchoEtiqueta + largo + 6, i * alto, anchoValor, alto), Qt::AlignLeft | Qt::AlignVCenter,
                       QStringLiteral("%1 %2").arg(m_datos[i].second).arg(m_unidad));
        }
        return;
    }

    const int base = height() - fm.height() - 8;
    const int arriba = fm.height() + 6;
    const double ancho = double(width()) / m_datos.size();
    const double barra = std::min(34.0, ancho * 0.6);
    p.setPen(QPen(Paleta::color(Paleta::Borde), 1));
    p.drawLine(QPointF(0, base + 0.5), QPointF(width(), base + 0.5));
    for (int i = 0; i < m_datos.size(); ++i) {
        const double x = i * ancho + (ancho - barra) / 2;
        const double alto = std::max(m_datos[i].second > 0 ? 3.0 : 0.0, (base - arriba) * m_datos[i].second / maximo);
        const bool pico = m_datos[i].second == maximo;
        QLinearGradient g(0, base - alto, 0, base);
        g.setColorAt(0, pico ? rojo : naranja);
        g.setColorAt(1, pico ? naranja : Paleta::color(Paleta::Amarillo));
        QPainterPath forma;
        forma.addRoundedRect(QRectF(x, base - alto, barra, alto), 5, 5);
        p.fillPath(forma, g);
        p.setPen(Paleta::color(Paleta::Texto2));
        p.drawText(QRectF(i * ancho, base + 4, ancho, fm.height()), Qt::AlignCenter, m_datos[i].first);
        if (m_datos[i].second > 0) {
            p.setPen(pico ? rojo : Paleta::color(Paleta::Texto2));
            p.drawText(QRectF(i * ancho, base - alto - fm.height() - 2, ancho, fm.height()), Qt::AlignCenter,
                       QString::number(m_datos[i].second));
        }
    }
}
