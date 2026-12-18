#include "Toon.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr double pi = 3.14159265358979323846;
}

Toon::Toon(double frequentieHz,
           double duurSec,
           double volume,
           Golfvorm golfvorm,
           double dempingPerSec,
           double attackSec)
    : m_frequentieHz(frequentieHz)
    , m_duurSec(duurSec)
    , m_volume(volume)
    , m_golfvorm(golfvorm)
    , m_dempingPerSec(dempingPerSec)
    , m_attackSec(attackSec)
{
    if (frequentieHz <= 0 || duurSec <= 0 || attackSec <= 0) {
        throw std::invalid_argument("Toon: frequentie, duur en attack moeten > 0 zijn");
    }
    if (volume < 0 || volume > 1) {
        throw std::invalid_argument("Toon: volume moet tussen 0 en 1 liggen");
    }
}

void Toon::mengIn(std::vector<float> &buffer, int sampleRate, double startSec) const
{
    const long begin = std::lround(startSec * sampleRate);
    const long aantal = static_cast<long>(m_duurSec * sampleRate);
    const double releaseSec = std::min(0.01, m_duurSec / 4); // tegen klikjes

    for (long i = 0; i < aantal; ++i) {
        const long index = begin + i;
        if (index < 0) {
            continue;
        }
        if (index >= static_cast<long>(buffer.size())) {
            break;
        }
        const double t = static_cast<double>(i) / sampleRate;
        double omhullende = std::min(1.0, t / m_attackSec) * std::exp(-m_dempingPerSec * t);
        const double resterend = m_duurSec - t;
        if (resterend < releaseSec) {
            omhullende *= resterend / releaseSec;
        }
        buffer[index] += static_cast<float>(m_volume * omhullende * golf(t));
    }
}

double Toon::getDuurSec() const
{
    return m_duurSec;
}

double Toon::getFrequentieHz() const
{
    return m_frequentieHz;
}

double Toon::frequentieVanMidi(int midiNoot)
{
    return 440.0 * std::pow(2.0, (midiNoot - 69) / 12.0);
}

double Toon::golf(double tijdSec) const
{
    const double sinus = std::sin(2 * pi * m_frequentieHz * tijdSec);
    switch (m_golfvorm) {
    case Golfvorm::Driehoek:
        return 2 / pi * std::asin(sinus);
    case Golfvorm::Blok:
        return sinus >= 0 ? 0.6 : -0.6; // blokgolf klinkt luider: iets stiller
    case Golfvorm::Sinus:
        break;
    }
    return sinus;
}
