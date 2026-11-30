#include "VentanaPrincipal.h"
#include "ModuloCliente.h"
#include "ModuloCocina.h"
#include "ModuloRepartidor.h"
#include "ui/LogoQuickBites.h"
#include <QStackedWidget>

VentanaPrincipal::VentanaPrincipal(QWidget *padre) : QMainWindow(padre)
{
    setWindowIcon(LogoQuickBites::iconoVentana());
    setMinimumSize(1100, 700);   // el módulo de cocina es el que más espacio necesita
    resize(1320, 820);

    m_pila = new QStackedWidget(this);
    setCentralWidget(m_pila);
    m_inicio = new PantallaInicio(m_pila);
    m_cliente = new ModuloCliente(m_pila);
    m_cocina = new ModuloCocina(m_pila);
    m_repartidor = new ModuloRepartidor(m_pila);
    m_pila->addWidget(m_inicio);
    m_pila->addWidget(m_cliente);
    m_pila->addWidget(m_cocina);
    m_pila->addWidget(m_repartidor);

    connect(m_inicio, &PantallaInicio::moduloElegido, this, &VentanaPrincipal::abrirModulo);
    connect(m_cliente, &ModuloCliente::volverAlInicio, this, &VentanaPrincipal::mostrarInicio);
    connect(m_cocina, &ModuloCocina::volverAlInicio, this, &VentanaPrincipal::mostrarInicio);
    connect(m_repartidor, &ModuloRepartidor::volverAlInicio, this, &VentanaPrincipal::mostrarInicio);
    mostrarInicio();
}

void VentanaPrincipal::mostrarInicio()
{
    setWindowTitle(QStringLiteral("QuickBites"));
    m_pila->setCurrentWidget(m_inicio);
    m_inicio->enfocar();
}

void VentanaPrincipal::abrirModulo(Modulo modulo)
{
    // Más adelante, aquí se elegirá el usuario de MySQL de privilegios mínimos del módulo.
    switch (modulo) {
    case Modulo::Cliente:
        setWindowTitle(QStringLiteral("QuickBites · Cliente"));
        m_cliente->mostrarLogin();
        m_pila->setCurrentWidget(m_cliente);
        break;
    case Modulo::Cocina:
        setWindowTitle(QStringLiteral("QuickBites · Administración/Cocina"));
        m_cocina->mostrarLogin();
        m_pila->setCurrentWidget(m_cocina);
        break;
    case Modulo::Repartidor:
        setWindowTitle(QStringLiteral("QuickBites · Repartidor"));
        m_repartidor->mostrarLogin();
        m_pila->setCurrentWidget(m_repartidor);
        break;
    }
}
