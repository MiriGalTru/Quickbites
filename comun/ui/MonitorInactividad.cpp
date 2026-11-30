#include "MonitorInactividad.h"
#include <QCoreApplication>
#include <QEvent>

MonitorInactividad::MonitorInactividad(int minutos, QObject *padre) : QObject(padre)
{
    m_temporizador.setSingleShot(true);
    m_temporizador.setInterval(minutos * 60 * 1000);
    connect(&m_temporizador, &QTimer::timeout, this, [this] {
        detener();
        emit inactivo();
    });
}

void MonitorInactividad::iniciar()
{
    if (!m_activo) QCoreApplication::instance()->installEventFilter(this);
    m_activo = true;
    m_temporizador.start();
}

void MonitorInactividad::detener()
{
    if (m_activo) QCoreApplication::instance()->removeEventFilter(this);
    m_activo = false;
    m_temporizador.stop();
}

bool MonitorInactividad::eventFilter(QObject *objeto, QEvent *evento)
{
    switch (evento->type()) {
    case QEvent::KeyPress:
    case QEvent::MouseButtonPress:
    case QEvent::MouseMove:
    case QEvent::Wheel:
    case QEvent::TouchBegin:
        m_temporizador.start();
        break;
    default:
        break;
    }
    return QObject::eventFilter(objeto, evento);
}
