#ifndef TROMMEL_H
#define TROMMEL_H

#include "Klank.h"

// Audio – een gesynthetiseerde trommelslag: de "BAM".
class Trommel final : public Klank
{
public:
    enum class Soort
    {
        Kick, // lage dreun: sinus waarvan de toonhoogte snel daalt
        Snare // klap: korte ruisstoot met een lage toon eronder
    };

    // Gooit std::invalid_argument bij een volume buiten [0, 1].
    Trommel(Soort soort, double volume);

    void mengIn(std::vector<float> &buffer, int sampleRate, double startSec) const override;
    double getDuurSec() const override;

private:
    double sample(double tijdSec, double &fase, int sampleRate, float ruis) const;

    Soort m_soort;
    double m_volume;
};

#endif // TROMMEL_H
