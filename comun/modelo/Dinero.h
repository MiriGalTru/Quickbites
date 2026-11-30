#pragma once
#include <QString>
#include <QLocale>

// Importes en centavos enteros: evita errores de punto flotante (RNF-06).
using Centavos = qint64;

namespace Dinero {

// $1,234.50 MXN
inline QString formato(Centavos c, bool conMoneda = true)
{
    const bool negativo = c < 0;
    const Centavos absoluto = negativo ? -c : c;
    const QString entero = QLocale(QLocale::English).toString(absoluto / 100);
    const QString texto = QStringLiteral("%1$%2.%3")
            .arg(negativo ? QStringLiteral("-") : QString())
            .arg(entero)
            .arg(absoluto % 100, 2, 10, QLatin1Char('0'));
    return conMoneda ? texto + QStringLiteral(" MXN") : texto;
}

// IVA contenido en un importe que ya lo incluye, redondeado al centavo.
inline Centavos ivaIncluido(Centavos total, int tasa)
{
    if (total <= 0) return 0;
    return (total * tasa * 2 + (100 + tasa)) / (2 * (100 + tasa));
}

}
