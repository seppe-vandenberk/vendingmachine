#include "NepAchtergrondSpeler.h"

#include <stdexcept>

NepAchtergrondSpeler::NepAchtergrondSpeler(double volume)
    : m_volume(volume)
{
}

void NepAchtergrondSpeler::start(const Deuntje & /*deuntje*/)
{
    m_bezig = true;
    ++m_aantalStarts;
}

void NepAchtergrondSpeler::stop()
{
    m_bezig = false;
}

bool NepAchtergrondSpeler::isBezig() const
{
    return m_bezig;
}

void NepAchtergrondSpeler::zetVolume(double volume)
{
    if (volume < 0 || volume > 1) {
        throw std::invalid_argument("NepAchtergrondSpeler: volume moet tussen 0 en 1 liggen");
    }
    m_volume = volume;
}

double NepAchtergrondSpeler::getVolume() const
{
    return m_volume;
}

int NepAchtergrondSpeler::getAantalStarts() const
{
    return m_aantalStarts;
}
