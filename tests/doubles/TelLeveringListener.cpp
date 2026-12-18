#include "TelLeveringListener.h"

void TelLeveringListener::onProductGeleverd(const std::string &vakCode,
                                            const std::string &productNaam)
{
    ++m_aantalGeleverd;
    m_laatsteVakCode = vakCode;
    m_laatsteProductNaam = productNaam;
}

void TelLeveringListener::onLeveringMislukt(LeveringFout fout,
                                            const std::string &omschrijving)
{
    ++m_aantalMislukt;
    m_laatsteFout = fout;
    m_laatsteOmschrijving = omschrijving;
}

int TelLeveringListener::getAantalGeleverd() const
{
    return m_aantalGeleverd;
}

int TelLeveringListener::getAantalMislukt() const
{
    return m_aantalMislukt;
}

const std::string &TelLeveringListener::getLaatsteVakCode() const
{
    return m_laatsteVakCode;
}

const std::string &TelLeveringListener::getLaatsteProductNaam() const
{
    return m_laatsteProductNaam;
}

LeveringFout TelLeveringListener::getLaatsteFout() const
{
    return m_laatsteFout;
}

const std::string &TelLeveringListener::getLaatsteOmschrijving() const
{
    return m_laatsteOmschrijving;
}
