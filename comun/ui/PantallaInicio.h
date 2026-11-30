#pragma once
#include <QWidget>

// Módulos del sistema. Cada uno se conectará a MySQL con su propio usuario
// de privilegios mínimos (RNF-04).
enum class Modulo { Cliente = 0, Cocina = 1, Repartidor = 2 };

// Pantalla de entrada del sistema integral: tres tarjetas con icono para
// elegir el módulo. También responde a las teclas 1, 2 y 3.
class PantallaInicio : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaInicio(QWidget *padre = nullptr);
    void enfocar();
signals:
    void moduloElegido(Modulo modulo);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    QWidget *m_primera = nullptr;
};
