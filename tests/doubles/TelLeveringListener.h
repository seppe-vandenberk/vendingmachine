#ifndef TELLEVERINGLISTENER_H
#define TELLEVERINGLISTENER_H

#include "LeveringListener.h"

#include <string>

// Test double – telt leverings- en foutmeldingen van BasisUitgifte (UC03, FR3, UC11).
class TelLeveringListener final : public LeveringListener
{
public:
    void onProductGeleverd(const std::string &vakCode,
                           const std::string &productNaam) override;
    void onLeveringMislukt(LeveringFout fout,
                           const std::string &omschrijving) override;

    int getAantalGeleverd() const;
    int getAantalMislukt() const;
    const std::string &getLaatsteVakCode() const;
    const std::string &getLaatsteProductNaam() const;
    LeveringFout getLaatsteFout() const;
    const std::string &getLaatsteOmschrijving() const;

private:
    int m_aantalGeleverd = 0;
    int m_aantalMislukt = 0;
    std::string m_laatsteVakCode;
    std::string m_laatsteProductNaam;
    LeveringFout m_laatsteFout = LeveringFout::GeenFout;
    std::string m_laatsteOmschrijving;
};

#endif // TELLEVERINGLISTENER_H
