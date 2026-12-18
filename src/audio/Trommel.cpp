#include "Trommel.h"

#include <cmath>
#include <random>
#include <stdexcept>

namespace {
constexpr double pi = 3.14159265358979323846;
}

Trommel::Trommel(Soort soort, double volume)
    : m_soort(soort)
    , m_volume(volume)
{
    if (volume < 0 || volume > 1) {
        throw std::invalid_argument("Trommel: volume moet tussen 0 en 1 liggen");
    }
}

void Trommel::mengIn(std::vector<float> &buffer, int sampleRate, double startSec) const
{
    std::mt19937 generator(7);
    std::uniform_real_distribution<float> willekeurig(-1.0f, 1.0f);

    const long begin = std::lround(startSec * sampleRate);
    const long aantal = static_cast<long>(getDuurSec() * sampleRate);
    double fase = 0.0;

    for (long i = 0; i < aantal; ++i) {
        const long index = begin + i;
        if (index >= static_cast<long>(buffer.size())) {
            break;
        }
        const double t = static_cast<double>(i) / sampleRate;
        const double waarde = sample(t, fase, sampleRate, willekeurig(generator));
        if (index >= 0) {
            buffer[index] += static_cast<float>(m_volume * waarde);
        }
    }
}

double Trommel::getDuurSec() const
{
    return m_soort == Soort::Kick ? 0.45 : 0.25;
}

double Trommel::sample(double tijdSec, double &fase, int sampleRate, float ruis) const
{
    if (m_soort == Soort::Kick) {
        const double frequentie = 50.0 + 110.0 * std::exp(-tijdSec * 30.0);
        fase += 2 * pi * frequentie / sampleRate;
        return std::sin(fase) * std::exp(-tijdSec * 8.0);
    }
    const double toon = std::sin(2 * pi * 185.0 * tijdSec) * std::exp(-tijdSec * 25.0);
    return 0.7 * ruis * std::exp(-tijdSec * 18.0) + 0.4 * toon;
}
