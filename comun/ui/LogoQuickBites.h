#pragma once
#include <QWidget>
#include <QPixmap>
#include <QIcon>

class QLabel;

// Marca QuickBites: logotipo del propietario (recursos/marca/logo.png) sobre una
// placa crema redondeada. Se usa en accesos, barra lateral, ticket e icono de ventana.
class LogoQuickBites : public QWidget
{
public:
    explicit LogoQuickBites(int lado, QWidget *padre = nullptr);
    QSize sizeHint() const override { return QSize(m_lado, m_lado); }
    static void dibujar(class QPainter &p, const QRectF &zona);
    static QPixmap pixmap(int lado);
    static QIcon iconoVentana();
    // Texto «QuickBites» con «Bites» en naranja.
    static QLabel *marcaTexto(int puntos, bool sobreOscuro, QWidget *padre = nullptr);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    int m_lado;
};
