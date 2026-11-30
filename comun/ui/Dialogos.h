#pragma once
#include <QDialog>
#include "Componentes.h"

class QVBoxLayout;
class QHBoxLayout;

// Diálogo con encabezado, cuerpo y botonera alineada a la derecha.
// Esc cancela; el botón marcado como predeterminado responde a Enter.
class DialogoBase : public QDialog
{
public:
    DialogoBase(const QString &titulo, const QString &subtitulo, QWidget *padre = nullptr,
                const QString &icono = QString());
    QVBoxLayout *cuerpo() const { return m_cuerpo; }
    QPushButton *agregarBoton(const QString &texto, TipoBoton tipo = TipoBoton::Secundario,
                              const QString &icono = QString());
    AvisoEnLinea *aviso() const { return m_aviso; }
private:
    QVBoxLayout *m_cuerpo;
    QHBoxLayout *m_botones;
    AvisoEnLinea *m_aviso;
};

namespace Dialogos {
// Confirmación proporcionada a la acción. Devuelve true solo si se acepta.
bool confirmar(QWidget *padre, const QString &titulo, const QString &mensaje,
               const QString &textoAceptar = QStringLiteral("Confirmar"), bool peligro = false);
void informar(QWidget *padre, const QString &titulo, const QString &mensaje,
              AvisoEnLinea::Tipo tipo = AvisoEnLinea::Info);
}
