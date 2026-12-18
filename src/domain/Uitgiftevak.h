#ifndef UITGIFTEVAK_H
#define UITGIFTEVAK_H

#include <string>

// Team C – UC03; bewaakt het fysieke uitgiftevak in zuiver C++ (AGENTS.md 2.7).
// Houdt bij of er een niet-opgehaald product klaarstaat voor de klant.
class Uitgiftevak
{
public:
    Uitgiftevak() = default;

    bool bevatProduct() const;
    const std::string &getVakCode() const;
    const std::string &getProductNaam() const;
    const std::string &getDetailMelding() const;

    // Plaatst een product in het uitgiftevak. Geeft false terug als het vak al vol is.
    // Gooit std::invalid_argument als productNaam leeg is.
    bool plaatsProduct(const std::string &vakCode,
                       const std::string &productNaam,
                       const std::string &detailMelding = {});

    // Geeft het product terug aan de klant en maakt het vak weer vrij.
    std::string neemUit();
    void leegVak();

private:
    bool m_bevatProduct = false;
    std::string m_vakCode;
    std::string m_productNaam;
    std::string m_detailMelding;
};

#endif // UITGIFTEVAK_H
