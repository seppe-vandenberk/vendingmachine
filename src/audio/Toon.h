#ifndef TOON_H
#define TOON_H

#include "Klank.h"

enum class Golfvorm
{
    Sinus,    // zacht, zuiver (piepjes, belletjes)
    Driehoek, // warm (melodie, bas)
    Blok      // scherp, "chiptune" (akkoorden, motorgebrom)
};

// Audio – een toon met vaste frequentie, een korte aanzet (attack) en een
// exponentiële uitsterving (demping).
class Toon final : public Klank
{
public:
    // Gooit std::invalid_argument bij frequentie, duur of attack <= 0,
    // of een volume buiten [0, 1].
    Toon(double frequentieHz,
         double duurSec,
         double volume,
         Golfvorm golfvorm = Golfvorm::Sinus,
         double dempingPerSec = 0.0,
         double attackSec = 0.005);

    void mengIn(std::vector<float> &buffer, int sampleRate, double startSec) const override;
    double getDuurSec() const override;

    double getFrequentieHz() const;

    // MIDI-nootnummer → frequentie (69 = A4 = 440 Hz).
    static double frequentieVanMidi(int midiNoot);

private:
    double golf(double tijdSec) const;

    double m_frequentieHz;
    double m_duurSec;
    double m_volume;
    Golfvorm m_golfvorm;
    double m_dempingPerSec;
    double m_attackSec;
};

#endif // TOON_H
