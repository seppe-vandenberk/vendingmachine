#include "Bedragweergave.h"

#include <QRegularExpression>

#include <cstdlib>

QString Bedragweergave::alsTekst(int cent)
{
    const QString teken = cent < 0 ? QStringLiteral("-") : QString();
    const int absoluut = std::abs(cent);
    return QStringLiteral("€ %1%2,%3")
        .arg(teken)
        .arg(absoluut / 100)
        .arg(absoluut % 100, 2, 10, QLatin1Char('0'));
}

std::optional<int> Bedragweergave::leesCent(const QString &tekst)
{
    // Optioneel €-teken, 1 tot 6 cijfers voor de komma, 0 tot 2 erna.
    // [0-9] en niet \d: \d aanvaardt ook niet-westerse cijfers.
    static const QRegularExpression patroon(
        QStringLiteral(R"(^\s*(?:€\s*)?([0-9]{1,6})(?:[.,]([0-9]{1,2}))?\s*$)"));

    const QRegularExpressionMatch match = patroon.match(tekst);
    if (!match.hasMatch())
        return std::nullopt;

    const int euro = match.captured(1).toInt();
    QString centen = match.captured(2);
    if (centen.size() == 1)
        centen += QLatin1Char('0'); // "1,5" → 50 cent
    return euro * 100 + centen.toInt(); // geen centen → "" → 0
}
