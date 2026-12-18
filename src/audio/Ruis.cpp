#include "Ruis.h"

#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>

namespace {
constexpr double pi = 3.14159265358979323846;
}

Ruis::Ruis(double duurSec,
           double volume,
           double minHelderheid,
           double maxHelderheid,
           double ratelHz,
           unsigned seed)
    : m_duurSec(duurSec)
    , m_volume(volume)
    , m_minHelderheid(minHelderheid)
    , m_maxHelderheid(maxHelderheid)
    , m_ratelHz(ratelHz)
    , m_seed(seed)
{
    if (duurSec <= 0 || ratelHz < 0) {
        throw std::invalid_argument("Ruis: duur moet > 0 en ratelfrequentie >= 0 zijn");
    }
    if (volume < 0 || volume > 1) {
        throw std::invalid_argument("Ruis: volume moet tussen 0 en 1 liggen");
    }
    if (minHelderheid <= 0 || maxHelderheid > 1 || minHelderheid > maxHelderheid) {
        throw std::invalid_argument("Ruis: helderheid moet 0 < min <= max <= 1 zijn");
    }
}

void Ruis::mengIn(std::vector<float> &buffer, int sampleRate, double startSec) const
{
    std::mt19937 generator(m_seed);
    std::uniform_real_distribution<double> willekeurig(-1.0, 1.0);

    const long begin = std::lround(startSec * sampleRate);
    const long aantal = static_cast<long>(m_duurSec * sampleRate);
    const double fadeSec = std::min(0.03, m_duurSec / 4);
    double gefilterd = 0.0;

    for (long i = 0; i < aantal; ++i) {
        const long index = begin + i;
        if (index >= static_cast<long>(buffer.size())) {
            break;
        }
        const double t = static_cast<double>(i) / sampleRate;
        const double voortgang = t / m_duurSec;

        // Laagdoorlaatfilter: helderheid stijgt en daalt (dof → scherp → dof).
        const double helderheid = m_minHelderheid
                                  + (m_maxHelderheid - m_minHelderheid) * std::sin(pi * voortgang);
        gefilterd += helderheid * (willekeurig(generator) - gefilterd);

        const double ratel = 0.7 + 0.3 * std::sin(2 * pi * m_ratelHz * t);
        const double fade = std::min({1.0, t / fadeSec, (m_duurSec - t) / fadeSec});

        if (index >= 0) {
            buffer[index] += static_cast<float>(m_volume * fade * ratel * gefilterd);
        }
    }
}

double Ruis::getDuurSec() const
{
    return m_duurSec;
}
