#include "AchtergrondMuziek.h"

#include "Toon.h"

AchtergrondMuziek::AchtergrondMuziek()
{
    voegAkkoordenToe();
    voegBasToe();
    voegMelodieToe();
}

std::string AchtergrondMuziek::getNaam() const
{
    return "Achtergrondmuziek";
}

void AchtergrondMuziek::voegAkkoordenToe()
{
    // Eén akkoord per maat, als zachte sinus-"pad" met trage aanzet.
    constexpr int akkoorden[4][4] = {
        {53, 57, 60, 64}, // Fmaj7
        {52, 55, 59, 62}, // Em7
        {50, 53, 57, 60}, // Dm7
        {48, 52, 55, 59}, // Cmaj7
    };
    for (int maat = 0; maat < 4; ++maat) {
        for (int noot : akkoorden[maat]) {
            voegToe(maat * maatSec,
                    std::make_unique<Toon>(Toon::frequentieVanMidi(noot), maatSec * 0.98, 0.10,
                                           Golfvorm::Sinus, 0.25, 0.40));
        }
    }
}

void AchtergrondMuziek::voegBasToe()
{
    // Grondtoon op tel 1 en 3 van elke maat.
    constexpr int grondtonen[4] = {41, 40, 38, 36}; // F2, E2, D2, C2
    for (int maat = 0; maat < 4; ++maat) {
        for (int tel : {0, 2}) {
            voegToe(maat * maatSec + tel * telSec,
                    std::make_unique<Toon>(Toon::frequentieVanMidi(grondtonen[maat]),
                                           2 * telSec * 0.95, 0.22, Golfvorm::Driehoek, 1.5, 0.05));
        }
    }
}

void AchtergrondMuziek::voegMelodieToe()
{
    struct Noot { int midi; int maat; double tel; };
    // Een kalme, dalende melodie die bij de akkoorden past.
    constexpr Noot melodie[] = {
        {69, 0, 0.0}, {72, 0, 1.5}, {76, 0, 3.0},
        {74, 1, 0.0}, {71, 1, 2.0},
        {72, 2, 0.0}, {69, 2, 1.5}, {65, 2, 3.0},
        {67, 3, 0.0}, {64, 3, 2.0},
    };
    for (const Noot &noot : melodie) {
        voegToe(noot.maat * maatSec + noot.tel * telSec,
                std::make_unique<Toon>(Toon::frequentieVanMidi(noot.midi), 1.2, 0.20,
                                       Golfvorm::Sinus, 2.5, 0.03)); // zachte aanslag
    }
}
