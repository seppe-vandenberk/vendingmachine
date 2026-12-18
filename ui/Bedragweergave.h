#ifndef BEDRAGWEERGAVE_H
#define BEDRAGWEERGAVE_H

#include <QString>

#include <optional>

// UI – zet bedragen in eurocent om naar tekst ("€ 1,50") en terug.
// Enkel notatie: of een bedrag geldig is (bv. veelvoud van 5 cent), beslist
// het domein. Rekent volledig in gehele centen, nooit met double.
class Bedragweergave
{
public:
    Bedragweergave() = delete;

    static QString alsTekst(int cent);

    // Leest "1,50", "1.5", "€ 2", "2" → cent. Geen geldig bedrag → std::nullopt.
    static std::optional<int> leesCent(const QString &tekst);
};

#endif // BEDRAGWEERGAVE_H
