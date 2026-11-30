#pragma once
#include <QWidget>

class QTabWidget;
class QTableWidget;
class QLineEdit;
class QComboBox;
class AvisoEnLinea;

// Gestión del catálogo (RF-31 a RF-35): platillos, categorías y extras con alta,
// edición, asociación platillo-extra y disponibilidad rápida mediante interruptores.
// No hay borrado físico: lo referenciado por pedidos se conserva.
class PantallaCatalogo : public QWidget
{
    Q_OBJECT
public:
    explicit PantallaCatalogo(QWidget *padre = nullptr);
    void recargar();
    void mostrarPestana(int indice);
private:
    void llenarPlatillos();
    void llenarCategorias();
    void llenarExtras();
    QTabWidget *m_pestanas;
    QTableWidget *m_platillos;
    QTableWidget *m_categorias;
    QTableWidget *m_extras;
    QLineEdit *m_buscarPlatillo;
    QComboBox *m_filtroCategoria;
    QLineEdit *m_buscarExtra;
    AvisoEnLinea *m_aviso;
};
