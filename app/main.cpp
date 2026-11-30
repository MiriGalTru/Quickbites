#include <QApplication>
#include "VentanaPrincipal.h"
#include "ui/Tema.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("QuickBites"));
    app.setOrganizationName(QStringLiteral("QuickBites"));
    Tema::aplicar(app);
    VentanaPrincipal ventana;
    ventana.show();
    return app.exec();
}
