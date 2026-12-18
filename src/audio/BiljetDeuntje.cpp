#include "BiljetDeuntje.h"

#include "Ruis.h"
#include "Toon.h"
#include "Trommel.h"

BiljetDeuntje::BiljetDeuntje()
{
    constexpr double intrekSec = 1.0;

    // Papier dat langs de rollen schuift.
    voegToe(0.0, std::make_unique<Ruis>(intrekSec, 0.55, 0.02, 0.25, 28.0));
    // Gebrom van het motortje.
    voegToe(0.0, std::make_unique<Toon>(110.0, intrekSec, 0.12, Golfvorm::Blok, 0.0, 0.05));
    // Klik: het biljet zit erin.
    voegToe(intrekSec, std::make_unique<Trommel>(Trommel::Soort::Snare, 0.25));
}

std::string BiljetDeuntje::getNaam() const
{
    return "Biljet opgeslorpt";
}
