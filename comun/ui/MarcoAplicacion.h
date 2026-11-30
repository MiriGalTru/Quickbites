#pragma once
#include <QWidget>
#include <QList>

class QStackedWidget;
class QVBoxLayout;
class QLabel;
class QPushButton;
class QButtonGroup;

// Estructura común después del login: barra lateral con el menú propio del rol
// (solo sus opciones, numeradas con atajos Ctrl+1…), usuario en sesión, botón
// de cierre de sesión y área de contenido.
class MarcoAplicacion : public QWidget
{
    Q_OBJECT
public:
    explicit MarcoAplicacion(const QString &modulo, QWidget *padre = nullptr);

    int agregarSeccion(const QString &icono, const QString &texto, QWidget *pagina);
    void irA(int indice);
    int actual() const;
    QWidget *pagina(int indice) const;
    void setUsuario(const QString &nombre, const QString &rol);
    void setInsignia(int indice, int valor);   // 0 oculta la insignia

signals:
    void seccionCambiada(int indice);
    void cerrarSesionSolicitado();

private:
    QVBoxLayout *m_menu;
    QButtonGroup *m_grupo;
    QStackedWidget *m_paginas;
    QList<QPushButton *> m_botones;
    QList<QLabel *> m_insignias;
    QLabel *m_avatar;
    QLabel *m_nombre;
    QLabel *m_rol;
};
