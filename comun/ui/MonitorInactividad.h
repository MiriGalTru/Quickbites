#pragma once
#include <QObject>
#include <QTimer>

// Detecta inactividad del usuario en toda la aplicación (teclado, ratón o rueda)
// y emite inactivo() al cumplirse el plazo configurado.
class MonitorInactividad : public QObject
{
    Q_OBJECT
public:
    explicit MonitorInactividad(int minutos, QObject *padre = nullptr);
    void iniciar();
    void detener();
    bool activo() const { return m_activo; }
signals:
    void inactivo();
protected:
    bool eventFilter(QObject *objeto, QEvent *evento) override;
private:
    QTimer m_temporizador;
    bool m_activo = false;
};
