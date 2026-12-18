#include "VakOntwerp.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

VakOntwerp::VakOntwerp(std::string code)
    : m_code(std::move(code))
{
    if (m_code.empty())
        throw std::invalid_argument("Een vak heeft een code nodig.");
}

const std::string &VakOntwerp::getCode() const
{
    return m_code;
}

const std::string &VakOntwerp::getProductNaam() const
{
    return m_productNaam;
}

int VakOntwerp::getPrijsCent() const
{
    return m_prijsCent;
}

int VakOntwerp::getVoorraad() const
{
    return m_voorraad;
}

int VakOntwerp::getCapaciteit() const
{
    return m_capaciteit;
}

bool VakOntwerp::heeftProduct() const
{
    return !m_productNaam.empty();
}

bool VakOntwerp::isUitverkocht() const
{
    return heeftProduct() && m_voorraad == 0;
}

void VakOntwerp::wijzigProduct(const std::string &productNaam)
{
    m_productNaam = zonderRandspaties(productNaam);
    if (!heeftProduct())
        m_voorraad = 0; // geen voorraad zonder product
}

void VakOntwerp::wijzigPrijs(int prijsCent)
{
    if (prijsCent <= 0 || prijsCent > kMaxPrijsCent)
        throw std::invalid_argument("De prijs moet tussen € 0,05 en € 100,00 liggen.");
    if (prijsCent % 5 != 0)
        throw std::invalid_argument("De prijs moet een veelvoud van 5 cent zijn.");
    m_prijsCent = prijsCent;
}

void VakOntwerp::wijzigCapaciteit(int capaciteit)
{
    if (capaciteit < 1 || capaciteit > kMaxCapaciteit)
        throw std::invalid_argument("De capaciteit moet tussen 1 en "
                                    + std::to_string(kMaxCapaciteit) + " liggen.");
    m_capaciteit = capaciteit;
    m_voorraad = std::min(m_voorraad, m_capaciteit);
}

void VakOntwerp::wijzigVoorraad(int voorraad)
{
    if (!heeftProduct() && voorraad != 0)
        throw std::invalid_argument("Een leeg vak kan geen voorraad hebben: kies eerst een product.");
    if (voorraad < 0 || voorraad > m_capaciteit)
        throw std::invalid_argument("De voorraad moet tussen 0 en de capaciteit ("
                                    + std::to_string(m_capaciteit) + ") liggen.");
    m_voorraad = voorraad;
}

void VakOntwerp::vulAan()
{
    if (heeftProduct())
        m_voorraad = m_capaciteit;
}

std::string VakOntwerp::zonderRandspaties(const std::string &tekst)
{
    const auto isSpatie = [](unsigned char teken) { return std::isspace(teken) != 0; };
    const auto begin = std::find_if_not(tekst.begin(), tekst.end(), isSpatie);
    const auto einde = std::find_if_not(tekst.rbegin(), tekst.rend(), isSpatie).base();
    return begin < einde ? std::string(begin, einde) : std::string();
}
