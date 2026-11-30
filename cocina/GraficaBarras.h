#pragma once
#include <QWidget>
#include <QList>
#include <QPair>

// Gráfica de barras sencilla dibujada con QPainter (sin dependencias extra).
// Horizontal para rankings; vertical para distribuciones por hora.
class GraficaBarras : public QWidget
{
public:
    enum Orientacion { Horizontal, Vertical };
    explicit GraficaBarras(Orientacion orientacion, QWidget *padre = nullptr);
    void setDatos(const QList<QPair<QString, double>> &datos, const QString &unidad);
    QSize minimumSizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
private:
    Orientacion m_orientacion;
    QList<QPair<QString, double>> m_datos;
    QString m_unidad;
};
