#pragma once
#include <QMainWindow>
#include "ui/PantallaInicio.h"

class QStackedWidget;
class ModuloCliente;
class ModuloCocina;
class ModuloRepartidor;

// Ventana única del sistema integral QuickBites: pantalla de inicio con la
// elección de módulo y los tres módulos (Cliente, Administración/Cocina y
// Repartidor). Solo un módulo está activo a la vez.
class VentanaPrincipal : public QMainWindow
{
    Q_OBJECT
public:
    explicit VentanaPrincipal(QWidget *padre = nullptr);
    void mostrarInicio();
    void abrirModulo(Modulo modulo);

    ModuloCliente *cliente() const { return m_cliente; }
    ModuloCocina *cocina() const { return m_cocina; }
    ModuloRepartidor *repartidor() const { return m_repartidor; }

private:
    QStackedWidget *m_pila;
    PantallaInicio *m_inicio;
    ModuloCliente *m_cliente;
    ModuloCocina *m_cocina;
    ModuloRepartidor *m_repartidor;
};
