#include "Deuntje.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

std::vector<float> Deuntje::genereer(int sampleRate) const
{
    if (sampleRate <= 0) {
        throw std::invalid_argument("Deuntje: sampleRate moet > 0 zijn");
    }

    std::vector<float> buffer(static_cast<std::size_t>(std::ceil(getDuurSec() * sampleRate)), 0.0f);
    for (const Plaatsing &plaatsing : m_klanken) {
        plaatsing.klank->mengIn(buffer, sampleRate, plaatsing.startSec);
    }

    // Normaliseren zodat het nooit clipt.
    float piek = 0.0f;
    for (float sample : buffer) {
        piek = std::max(piek, std::abs(sample));
    }
    constexpr float maxPiek = 0.9f;
    if (piek > maxPiek) {
        const float factor = maxPiek / piek;
        for (float &sample : buffer) {
            sample *= factor;
        }
    }
    return buffer;
}

double Deuntje::getDuurSec() const
{
    double einde = 0.0;
    for (const Plaatsing &plaatsing : m_klanken) {
        einde = std::max(einde, plaatsing.startSec + plaatsing.klank->getDuurSec());
    }
    return einde;
}

void Deuntje::voegToe(double startSec, std::unique_ptr<Klank> klank)
{
    if (startSec < 0 || !klank) {
        throw std::invalid_argument("Deuntje: ongeldige klank of starttijd");
    }
    m_klanken.push_back({startSec, std::move(klank)});
}
