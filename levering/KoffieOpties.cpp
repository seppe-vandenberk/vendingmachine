#include "KoffieOpties.h"

#include <stdexcept>

KoffieOpties::KoffieOpties(int melkNiveau, int suikerNiveau)
{
    setMelkNiveau(melkNiveau);
    setSuikerNiveau(suikerNiveau);
}

int KoffieOpties::getMelkNiveau() const
{
    return m_melkNiveau;
}

void KoffieOpties::setMelkNiveau(int niveau)
{
    if (niveau < 0 || niveau > 2) {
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
    if (niveau < 0 || niveau > 3) {
        throw std::invalid_argument("KoffieOpties: suikerniveau moet tussen 0 en 3 liggen");
    }
    m_suikerNiveau = niveau;
}

int KoffieOpties::berekenMeerprijsCent() const
{
    return (m_melkNiveau + m_suikerNiveau) * m_meerprijsCentPerEenheid;
}

QString KoffieOpties::omschrijving() const
{
    return QString("Espresso (melk: %1, suiker: %2)")
        .arg(m_melkNiveau)
        .arg(m_suikerNiveau);
}
