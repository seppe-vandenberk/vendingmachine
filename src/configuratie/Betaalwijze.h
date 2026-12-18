#ifndef BETAALWIJZE_H
#define BETAALWIJZE_H

#include <array>

// Configuratie – de betaalwijzen die een automaat kan aanbieden (UC02).
// Welke Betaling-implementatie (Strategy) erbij hoort, kiest later de
// AutomaatBuilder (Team B): Muntbetaling, Briefgeldbetaling, ContactlozeBetaling.
enum class Betaalwijze
{
    Munten,
    Biljetten,
    Contactloos
};

// Alle betaalwijzen, in de volgorde waarin ze getoond worden.
inline constexpr std::array<Betaalwijze, 3> alleBetaalwijzen{
    Betaalwijze::Munten, Betaalwijze::Biljetten, Betaalwijze::Contactloos
};

#endif // BETAALWIJZE_H
