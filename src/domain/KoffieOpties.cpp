#include "KoffieOpties.h"

#include <stdexcept>

KoffieOpties::KoffieOpties(int melkNiveau, int suikerNiveau, int meerprijsCentPerEenheid)
    : m_meerprijsCentPerEenheid(meerprijsCentPerEenheid)
{
    if (meerprijsCentPerEenheid < 0) {
        throw std::invalid_argument("KoffieOpties: meerprijs per eenheid mag niet negatief zijn");
    }
    setMelkNiveau(melkNiveau);
    setSuikerNiveau(suikerNiveau);
}

int KoffieOpties::getMelkNiveau() const
{
    return m_melkNiveau;
}

void KoffieOpties::setMelkNiveau(int niveau)
{
    if (niveau < kMinNiveau || niveau > kMaxMelkNiveau) {
        throw std::invalid_argument("KoffieOpties: melkniveau moet tussen 0 en 2 liggen");
    }
    m_melkNiveau = niveau;
}

int KoffieOpties::getSuikerNiveau() const
{
    return m_suikerNiveau;
}

void KoffieOpties::setSuikerNiveau(int niveau)
{
    if (niveau < kMinNiveau || niveau > kMaxSuikerNiveau) {
        throw std::invalid_argument("KoffieOpties: suikerniveau moet tussen 0 en 3 liggen");
    }
    m_suikerNiveau = niveau;
}

int KoffieOpties::getMeerprijsCentPerEenheid() const
{
    return m_meerprijsCentPerEenheid;
}

bool KoffieOpties::heeftSupplementen() const
{
    return m_melkNiveau > 0 || m_suikerNiveau > 0;
}

int KoffieOpties::berekenMeerprijsCent() const
{
    return (m_melkNiveau + m_suikerNiveau) * m_meerprijsCentPerEenheid;
}

std::string KoffieOpties::omschrijving() const
{
    if (!heeftSupplementen()) {
        return "zonder supplementen";
    }
    return "melk: " + std::to_string(m_melkNiveau)
           + ", suiker: " + std::to_string(m_suikerNiveau);
}

std::string KoffieOpties::omschrijving(const std::string &productNaam) const
{
    if (productNaam.empty()) {
        return omschrijving();
    }
    if (!heeftSupplementen()) {
        return productNaam;
    }
    return productNaam + " (" + omschrijving() + ")";
}
