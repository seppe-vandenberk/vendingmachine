#include "Uitgiftevak.h"

#include <stdexcept>

bool Uitgiftevak::bevatProduct() const
{
    return m_bevatProduct;
}

const std::string &Uitgiftevak::getVakCode() const
{
    return m_vakCode;
}

const std::string &Uitgiftevak::getProductNaam() const
{
    return m_productNaam;
}

const std::string &Uitgiftevak::getDetailMelding() const
{
    return m_detailMelding;
}

bool Uitgiftevak::plaatsProduct(const std::string &vakCode,
                                const std::string &productNaam,
                                const std::string &detailMelding)
{
    if (productNaam.empty()) {
        throw std::invalid_argument("Uitgiftevak: productnaam mag niet leeg zijn");
    }
    if (m_bevatProduct) {
        return false;
    }

    m_bevatProduct = true;
    m_vakCode = vakCode;
    m_productNaam = productNaam;
    m_detailMelding = detailMelding;
    return true;
}

std::string Uitgiftevak::neemUit()
{
    std::string productNaam = m_productNaam;
    leegVak();
    return productNaam;
}

void Uitgiftevak::leegVak()
{
    if (!m_bevatProduct) {
        return;
    }

    m_bevatProduct = false;
    m_vakCode.clear();
    m_productNaam.clear();
    m_detailMelding.clear();
}
