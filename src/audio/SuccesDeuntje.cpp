#include "SuccesDeuntje.h"

#include "Toon.h"
#include "Trommel.h"

SuccesDeuntje::SuccesDeuntje()
{
    voegMelodieToe();
    voegBasToe();
    voegDrumsToe();
    voegBamBamToe();
}

std::string SuccesDeuntje::getNaam() const
{
    return "Betaling gelukt";
}

double SuccesDeuntje::bamStartSec(int bam)
{
    // Direct na de melodie (achtste 16) zou de eerste BAM vallen; eerst de
    // pauze, dan BAM, één tel later de tweede BAM.
    constexpr int bamAchtsten[] = {16, 18};
    return bamAchtsten[bam == 0 ? 0 : 1] * achtsteSec + pauzeVoorBamBamSec;
}

void SuccesDeuntje::voegMelodieToe()
{
    struct Noot { int midi; int start; int lengte; };
    // Twee maten: een opgewekte hook die eindigt op een hoge D.
    constexpr Noot melodie[] = {
        {74, 0, 1}, {79, 1, 1}, {79, 2, 1}, {81, 3, 1}, {83, 4, 2}, {81, 6, 1}, {79, 7, 1},
        {76, 8, 1}, {79, 9, 1}, {81, 10, 1}, {83, 11, 1}, {86, 12, 3},
    };
    for (const Noot &noot : melodie) {
        voegNootToe(noot.midi, noot.start, noot.lengte);
    }
}

void SuccesDeuntje::voegNootToe(int midiNoot, int startAchtste, int lengteAchtsten)
{
    const double start = startAchtste * achtsteSec;
    const double duur = lengteAchtsten * achtsteSec * 0.95;
    const double frequentie = Toon::frequentieVanMidi(midiNoot);

    voegToe(start, std::make_unique<Toon>(frequentie, duur, 0.45, Golfvorm::Driehoek, 3.0));
    // Glinstering een octaaf hoger.
    voegToe(start, std::make_unique<Toon>(frequentie * 2, duur, 0.10, Golfvorm::Sinus, 6.0));
}

void SuccesDeuntje::voegBasToe()
{
    // G – E – C – D, elk een halve maat.
    constexpr int bas[] = {43, 40, 48, 50};
    for (int i = 0; i < 4; ++i) {
        voegToe(i * 4 * achtsteSec,
                std::make_unique<Toon>(Toon::frequentieVanMidi(bas[i]), 4 * achtsteSec * 0.9,
                                       0.40, Golfvorm::Driehoek, 1.5));
    }
}

void SuccesDeuntje::voegDrumsToe()
{
    for (int achtste = 0; achtste < 16; achtste += 4) {
        voegToe(achtste * achtsteSec, std::make_unique<Trommel>(Trommel::Soort::Kick, 0.6));
        voegToe((achtste + 2) * achtsteSec, std::make_unique<Trommel>(Trommel::Soort::Snare, 0.4));
    }
}

void SuccesDeuntje::voegBamBamToe()
{
    // BAM ... BAM: G-groot akkoord met kick + snare, de tweede met een hoge B erbij.
    constexpr int akkoord[] = {55, 67, 71, 74, 79};

    for (int bam = 0; bam < 2; ++bam) {
        const double start = bamStartSec(bam);
        for (int noot : akkoord) {
            voegToe(start, std::make_unique<Toon>(Toon::frequentieVanMidi(noot), 0.6, 0.16,
                                                  Golfvorm::Blok, 4.0));
        }
        if (bam == 1) {
            voegToe(start, std::make_unique<Toon>(Toon::frequentieVanMidi(83), 0.6, 0.16,
                                                  Golfvorm::Blok, 4.0));
        }
        voegToe(start, std::make_unique<Trommel>(Trommel::Soort::Kick, 0.9));
        voegToe(start, std::make_unique<Trommel>(Trommel::Soort::Snare, 0.8));
    }
}
