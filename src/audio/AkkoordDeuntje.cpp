#include "AkkoordDeuntje.h"

#include "Toon.h"

AkkoordDeuntje::AkkoordDeuntje()
{
    voegToe(0.00, std::make_unique<Toon>(Toon::frequentieVanMidi(88), 0.12, 0.5)); // E6
    voegToe(0.14, std::make_unique<Toon>(Toon::frequentieVanMidi(93), 0.30, 0.5,   // A6
                                         Golfvorm::Sinus, 4.0));
}

std::string AkkoordDeuntje::getNaam() const
{
    return "Betaling akkoord";
}
