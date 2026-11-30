#include "Tema.h"
#include <QApplication>
#include <QPalette>
#include <QStyleFactory>
#include <QFont>
#include <algorithm>
#include <utility>
#include <vector>

QColor Paleta::color(const char *hex)
{
    return QColor::fromString(QLatin1StringView(hex));
}

namespace {

// Los selectores usan nombres de objeto (setObjectName) para no afectar
// controles ajenos; los tokens @color se sustituyen por la paleta.
const char *const QSS = R"(
QWidget { font-family: "Segoe UI"; font-size: 14px; color: @Tinta; }
QMainWindow, QDialog, QWidget#fondo { background: @Fondo; }
QLabel { background: transparent; }
QScrollArea { background: transparent; border: none; }
QScrollArea > QWidget > QWidget#lienzo { background: transparent; }
QWidget#lienzo, QWidget#pagina { background: transparent; }

QFrame#tarjeta { background: @Superficie; border: 1px solid @Borde; border-radius: 14px; }
QFrame#tarjetaSuave { background: @Superficie2; border: 1px solid @Borde; border-radius: 12px; }
QFrame#separador { background: @Borde; border: none; max-height: 1px; min-height: 1px; }

QLabel#tituloPagina { font-size: 24px; font-weight: 700; }
QLabel#subtituloPagina, QLabel#tenue { color: @Texto2; }
QLabel#muyTenue { color: @Texto3; font-size: 12px; }
QLabel#seccion { font-size: 16px; font-weight: 700; }
QLabel#eyebrow { color: @Rojo; font-size: 11px; font-weight: 700; letter-spacing: 1px; }
QLabel#etiquetaCampo { font-weight: 600; font-size: 13px; }
QLabel#ayudaCampo { color: @Texto3; font-size: 12px; }
QLabel#errorCampo { color: @Error; font-size: 12px; }
QLabel#importe { font-weight: 700; }
QLabel#importeGrande { font-size: 22px; font-weight: 800; color: @Rojo; }
QLabel#folioGrande { font-size: 20px; font-weight: 800; letter-spacing: 1px; }
QLabel#metricaValor { font-size: 22px; font-weight: 800; }
QLabel#nota { background: @AmarilloSuave; color: #6B4A00; border-radius: 8px; padding: 6px 10px; font-size: 13px; }

QLineEdit, QPlainTextEdit, QTextEdit, QComboBox, QSpinBox, QDateEdit {
    background: @Superficie; border: 1px solid @BordeFuerte; border-radius: 9px;
    padding: 8px 10px; selection-background-color: @NaranjaSuave; selection-color: @Tinta; }
QLineEdit:focus, QPlainTextEdit:focus, QTextEdit:focus, QComboBox:focus, QSpinBox:focus, QDateEdit:focus {
    border: 2px solid @Naranja; padding: 7px 9px; }
QLineEdit[error="true"], QPlainTextEdit[error="true"], QComboBox[error="true"], QSpinBox[error="true"], QDateEdit[error="true"] {
    border: 2px solid @Error; padding: 7px 9px; }
QLineEdit:disabled, QPlainTextEdit:disabled, QComboBox:disabled, QSpinBox:disabled, QDateEdit:disabled {
    background: @Superficie2; color: @Texto3; }
QLineEdit, QComboBox, QDateEdit { min-height: 22px; }
QAbstractSpinBox QLineEdit, QComboBox QLineEdit { padding: 0; border: none; background: transparent; min-height: 0; }
QComboBox, QDateEdit { padding-right: 30px; }
QSpinBox::up-button, QSpinBox::down-button { width: 0; height: 0; border: none; subcontrol-origin: border; }
QSpinBox#numeroCantidad { padding: 2px 4px; min-height: 28px; font-weight: 700; font-size: 15px; }
QSpinBox#numeroCantidad:focus { padding: 1px 3px; }
QComboBox::drop-down, QDateEdit::drop-down { subcontrol-origin: padding; subcontrol-position: center right; width: 28px; border: none; }
QComboBox::down-arrow, QDateEdit::down-arrow { image: url(:/iconos/flecha-abajo.svg); width: 14px; height: 14px; }
QComboBox QAbstractItemView { background: @Superficie; border: 1px solid @Borde; outline: 0; padding: 4px;
    selection-background-color: @NaranjaSuave; selection-color: @Tinta; }
QComboBox QAbstractItemView::item { min-height: 32px; padding: 0 8px; }

QPushButton { background: @Superficie; border: 1px solid @BordeFuerte; border-radius: 9px;
    padding: 9px 16px; font-weight: 600; color: @Tinta; }
QPushButton:hover { background: @Superficie2; border-color: @Naranja; }
QPushButton:focus { border: 2px solid @Naranja; padding: 8px 15px; }
QPushButton:pressed { background: @Borde; }
QPushButton:disabled { color: @Texto3; background: @Superficie2; border-color: @Borde; }
QPushButton#primario { background: @Rojo; color: #FFFFFF; border: 1px solid @Rojo; }
QPushButton#primario:hover { background: @RojoOscuro; border-color: @RojoOscuro; }
QPushButton#primario:focus { border: 2px solid @Amarillo; }
QPushButton#primario:pressed { background: #8C231C; }
QPushButton#primario:disabled { background: #E2A9A2; border-color: #E2A9A2; color: #FFFFFF; }
QPushButton#peligro { color: @Error; border-color: #E8B7B1; }
QPushButton#peligro:hover { background: @ErrorSuave; border-color: @Error; }
QPushButton#fantasma { background: transparent; border: 1px solid transparent; color: @Rojo; }
QPushButton#fantasma:hover { background: @RojoSuave; }
QPushButton#fantasma:focus { border: 2px solid @Naranja; }
QPushButton#enlace { background: transparent; border: none; color: @Rojo; padding: 2px 4px; font-weight: 700; }
QPushButton#enlace:hover { color: @RojoOscuro; text-decoration: underline; }
QPushButton#enlace:focus { border: 1px solid @Naranja; border-radius: 4px; }

QToolButton#botonIcono { background: transparent; border: 1px solid transparent; border-radius: 9px; padding: 6px; }
QToolButton#botonIcono:hover { background: @Superficie2; border-color: @Borde; }
QToolButton#botonIcono:focus { border: 2px solid @Naranja; }
QToolButton#botonIcono:pressed { background: @Borde; }
QToolButton#botonIcono:disabled { background: transparent; }
QToolButton#botonCantidad { background: @Superficie2; border: 1px solid @Borde; border-radius: 8px; padding: 4px; }
QToolButton#botonCantidad:hover { border-color: @Naranja; }
QToolButton#botonCantidad:focus { border: 2px solid @Naranja; }

QPushButton#chip { background: @Superficie; border: 1px solid @Borde; border-radius: 17px; padding: 7px 14px; font-weight: 600; }
QPushButton#chip:hover { border-color: @Naranja; }
QPushButton#chip:checked { background: @Rojo; border-color: @Rojo; color: #FFFFFF; }
QPushButton#chip:focus { border: 2px solid @Naranja; padding: 6px 13px; }
QPushButton#chip:checked:focus { border: 2px solid @Amarillo; }

QPushButton#opcionTarjeta { text-align: left; background: @Superficie; border: 1px solid @Borde; border-radius: 12px; padding: 14px 16px; }
QPushButton#opcionTarjeta:hover { border-color: @Naranja; }
QPushButton#opcionTarjeta:checked { background: @RojoSuave; border: 2px solid @Rojo; padding: 13px 15px; }
QPushButton#opcionTarjeta:focus { border: 2px solid @Naranja; padding: 13px 15px; }

QFrame#barraLateral { background: @Barra; }
QFrame#barraLateral QLabel { color: @BarraTexto; }
QFrame#barraLateral QLabel#tenueBarra { color: @BarraTexto2; font-size: 12px; }
QFrame#barraLateral QFrame#separadorBarra { background: #46302A; max-height: 1px; min-height: 1px; }
QPushButton#navegacion { text-align: left; padding: 11px 14px; border-radius: 10px; border: 1px solid transparent;
    background: transparent; color: @BarraTexto; font-weight: 600; }
QPushButton#navegacion:hover { background: @BarraHover; }
QPushButton#navegacion:checked { color: #FFFFFF; border: 1px solid #D9502A;
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 @Rojo, stop:1 @Naranja); }
QPushButton#navegacion:focus { border: 2px solid @Amarillo; }
QPushButton#salirBarra { text-align: left; padding: 10px 14px; border-radius: 10px; background: transparent;
    color: @BarraTexto2; border: 1px solid #4A3530; font-weight: 600; }
QPushButton#salirBarra:hover { background: @BarraHover; color: #FFFFFF; }
QPushButton#salirBarra:focus { border: 2px solid @Amarillo; }
QLabel#insignia { background: @Amarillo; color: @Tinta; border-radius: 10px; font-size: 11px; font-weight: 800; padding: 0 6px; }
QLabel#avatar { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 @Naranja, stop:1 @Rojo);
    color: #FFFFFF; border-radius: 19px; font-weight: 800; font-size: 14px; }

QFrame#bannerVistaPrevia { background: @AmarilloSuave; border: none; border-bottom: 1px solid #EBD49A; }
QFrame#bannerVistaPrevia QLabel { color: #6B4A00; font-size: 12px; }
QFrame#bannerAlerta { background: @RojoSuave; border: 1px solid #EBB5AE; border-radius: 12px; }

QTableWidget { background: @Superficie; border: 1px solid @Borde; border-radius: 12px; gridline-color: transparent;
    alternate-background-color: #FCF8F3; selection-background-color: @NaranjaSuave; selection-color: @Tinta; outline: 0; }
QTableWidget::item { padding: 4px 10px; border-bottom: 1px solid #F1E7DC; }
QTableWidget::item:focus { border: 1px solid @Naranja; }
QHeaderView::section { background: @Superficie2; color: @Texto2; font-weight: 700; font-size: 12px; padding: 9px 10px;
    border: none; border-bottom: 1px solid @Borde; }
QTableCornerButton::section { background: @Superficie2; border: none; }

QTabWidget::pane { border: none; top: -1px; }
QTabBar::tab { background: transparent; padding: 10px 18px; color: @Texto2; font-weight: 700; border: none;
    border-bottom: 3px solid transparent; }
QTabBar::tab:hover { color: @Tinta; }
QTabBar::tab:selected { color: @Rojo; border-bottom: 3px solid @Rojo; }
QTabBar::tab:focus { color: @Rojo; }

QScrollBar:vertical { background: transparent; width: 11px; margin: 2px; }
QScrollBar::handle:vertical { background: #D9C9B8; border-radius: 4px; min-height: 32px; }
QScrollBar::handle:vertical:hover { background: #C5B19D; }
QScrollBar:horizontal { background: transparent; height: 11px; margin: 2px; }
QScrollBar::handle:horizontal { background: #D9C9B8; border-radius: 4px; min-width: 32px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: none; }

QCheckBox, QRadioButton { spacing: 9px; background: transparent; }
QCheckBox::indicator { width: 18px; height: 18px; border: 2px solid @BordeFuerte; border-radius: 5px; background: #FFFFFF; }
QCheckBox::indicator:hover { border-color: @Naranja; }
QCheckBox::indicator:checked { background: @Rojo; border-color: @Rojo; image: url(:/iconos/check-blanco.svg); }
QCheckBox::indicator:disabled { background: @Superficie2; border-color: @Borde; }
QCheckBox::indicator:focus { border: 2px solid @Naranja; }
QCheckBox::indicator:checked:focus { border: 2px solid @Amarillo; }
QRadioButton::indicator { width: 14px; height: 14px; border: 2px solid @BordeFuerte; border-radius: 9px; background: #FFFFFF; }
QRadioButton::indicator:hover { border-color: @Naranja; }
QRadioButton::indicator:checked { width: 8px; height: 8px; border: 5px solid @Rojo; border-radius: 9px; }
QRadioButton::indicator:disabled { background: @Superficie2; border-color: @Borde; }
QRadioButton::indicator:focus { border-color: @Naranja; }

QLabel#avisoError { background: @ErrorSuave; color: @Error; border: 1px solid #EFC3BD; border-radius: 9px; padding: 10px 12px; }
QLabel#avisoExito { background: @ExitoSuave; color: @Exito; border: 1px solid #BFE0CB; border-radius: 9px; padding: 10px 12px; }
QLabel#avisoInfo { background: @InfoSuave; color: @Info; border: 1px solid #C5D7E8; border-radius: 9px; padding: 10px 12px; }
QLabel#avisoAlerta { background: @AmarilloSuave; color: #7A5200; border: 1px solid #EBD49A; border-radius: 9px; padding: 10px 12px; }

QToolTip { background: @Tinta; color: #FFFFFF; border: none; padding: 6px 8px; }
QSplitter::handle { background: transparent; }
QCalendarWidget QWidget#qt_calendar_navigationbar { background: @Rojo; }
QCalendarWidget QToolButton { color: #FFFFFF; background: transparent; font-weight: 700; padding: 4px 8px; }
QCalendarWidget QAbstractItemView { selection-background-color: @Rojo; selection-color: #FFFFFF; }
QMessageBox QLabel { min-width: 280px; }
)";

}

QString Tema::hojaDeEstilo()
{
    using Par = std::pair<QString, QString>;
    std::vector<Par> tokens = {
        {"@RojoOscuro", Paleta::RojoOscuro}, {"@RojoSuave", Paleta::RojoSuave}, {"@Rojo", Paleta::Rojo},
        {"@NaranjaSuave", Paleta::NaranjaSuave}, {"@Naranja", Paleta::Naranja},
        {"@AmarilloSuave", Paleta::AmarilloSuave}, {"@Amarillo", Paleta::Amarillo},
        {"@Tinta", Paleta::Tinta}, {"@Texto2", Paleta::Texto2}, {"@Texto3", Paleta::Texto3},
        {"@Fondo", Paleta::Fondo}, {"@Superficie2", Paleta::Superficie2}, {"@Superficie", Paleta::Superficie},
        {"@BordeFuerte", Paleta::BordeFuerte}, {"@Borde", Paleta::Borde},
        {"@BarraHover", Paleta::BarraHover}, {"@BarraTexto2", Paleta::BarraTexto2},
        {"@BarraTexto", Paleta::BarraTexto}, {"@Barra", Paleta::Barra},
        {"@ExitoSuave", Paleta::ExitoSuave}, {"@Exito", Paleta::Exito},
        {"@InfoSuave", Paleta::InfoSuave}, {"@Info", Paleta::Info},
        {"@ErrorSuave", Paleta::ErrorSuave}, {"@Error", Paleta::Error},
    };
    // Primero los nombres más largos para que @Rojo no reemplace parte de @RojoSuave.
    std::sort(tokens.begin(), tokens.end(), [](const Par &a, const Par &b) { return a.first.size() > b.first.size(); });
    QString hoja = QString::fromUtf8(QSS);
    for (const auto &[token, valor] : tokens) hoja.replace(token, valor);
    return hoja;
}

void Tema::aplicar(QApplication &app)
{
    app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    QFont fuente(QStringLiteral("Segoe UI"), 10);
    app.setFont(fuente);

    QPalette p;
    p.setColor(QPalette::Window, Paleta::color(Paleta::Fondo));
    p.setColor(QPalette::WindowText, Paleta::color(Paleta::Tinta));
    p.setColor(QPalette::Base, Paleta::color(Paleta::Superficie));
    p.setColor(QPalette::AlternateBase, QColor(0xFC, 0xF8, 0xF3));
    p.setColor(QPalette::Text, Paleta::color(Paleta::Tinta));
    p.setColor(QPalette::Button, Paleta::color(Paleta::Superficie));
    p.setColor(QPalette::ButtonText, Paleta::color(Paleta::Tinta));
    p.setColor(QPalette::Highlight, Paleta::color(Paleta::Rojo));
    p.setColor(QPalette::HighlightedText, Qt::white);
    p.setColor(QPalette::ToolTipBase, Paleta::color(Paleta::Tinta));
    p.setColor(QPalette::ToolTipText, Qt::white);
    p.setColor(QPalette::PlaceholderText, Paleta::color(Paleta::Texto3));
    p.setColor(QPalette::Disabled, QPalette::Text, Paleta::color(Paleta::Texto3));
    p.setColor(QPalette::Disabled, QPalette::ButtonText, Paleta::color(Paleta::Texto3));
    p.setColor(QPalette::Disabled, QPalette::WindowText, Paleta::color(Paleta::Texto3));
    app.setPalette(p);
    app.setStyleSheet(hojaDeEstilo());
}
