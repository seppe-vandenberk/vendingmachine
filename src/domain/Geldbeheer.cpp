#include "Geldbeheer.h"

#include <stdexcept>

Geldbeheer::Geldbeheer(int capaciteitPerBuisje)
    : m_capaciteitPerBuisje(capaciteitPerBuisje)
{
    if (capaciteitPerBuisje <= 0) {
        throw std::invalid_argument("Geldbeheer: capaciteit per buisje moet > 0 zijn");
    }
    for (Munt munt : alleMunten) {
        m_buisjes[static_cast<int>(munt)] = 0;
    }
}

bool Geldbeheer::kanWisselgeldGeven(int bedragCent, const std::vector<int> &extraMunten) const
{
    if (bedragCent < 0) {
        return false;
    }
    return m_wisselgeld.bereken(bedragCent, buisjesNaStorting(extraMunten)).has_value();
}

void Geldbeheer::stort(const std::vector<int> &coupures)
{
    for (int coupure : coupures) {
        auto buisje = m_buisjes.find(coupure);
        if (buisje != m_buisjes.end() && buisje->second < m_capaciteitPerBuisje) {
            ++buisje->second;
        } else {
            ++m_kassa[coupure];
        }
    }
}

std::vector<int> Geldbeheer::geefWisselgeld(int bedragCent)
{
    const auto munten = m_wisselgeld.bereken(bedragCent, m_buisjes);
    if (!munten) {
        throw std::runtime_error("Geldbeheer: onvoldoende wisselgeld in de buisjes");
    }
    for (int munt : *munten) {
        --m_buisjes[munt];
    }
    return *munten;
}

void Geldbeheer::vulBuisjeAan(Munt munt, int aantal)
{
    if (aantal <= 0) {
        throw std::invalid_argument("Geldbeheer: aantal moet > 0 zijn");
    }
    int &inBuisje = m_buisjes[static_cast<int>(munt)];
    if (inBuisje + aantal > m_capaciteitPerBuisje) {
        throw std::invalid_argument("Geldbeheer: capaciteit van het buisje overschreden");
    }
    inBuisje += aantal;
}

std::map<int, int> Geldbeheer::legeKassa()
{
    std::map<int, int> inhoud;
    inhoud.swap(m_kassa);
    return inhoud;
}

int Geldbeheer::getAantalInBuisje(Munt munt) const
{
    return m_buisjes.at(static_cast<int>(munt));
}

int Geldbeheer::getCapaciteitPerBuisje() const
{
    return m_capaciteitPerBuisje;
}

int Geldbeheer::getKassaTotaalCent() const
{
    int totaal = 0;
    for (const auto &[coupure, aantal] : m_kassa) {
        totaal += coupure * aantal;
    }
    return totaal;
}

std::map<int, int> Geldbeheer::buisjesNaStorting(const std::vector<int> &coupures) const
{
    std::map<int, int> buisjes = m_buisjes;
    for (int coupure : coupures) {
        auto buisje = buisjes.find(coupure);
        if (buisje != buisjes.end() && buisje->second < m_capaciteitPerBuisje) {
            ++buisje->second;
        }
    }
    return buisjes;
}
