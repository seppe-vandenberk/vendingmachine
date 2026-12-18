#ifndef VOORBEELDONTWERPEN_H
#define VOORBEELDONTWERPEN_H

#include "AutomaatOntwerp.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

// Configuratie – maakt de drie voorbeeldautomaten (snoep, drank, koffie)
// waarmee de app opstart, zodat de configurator meteen iets toont.
// Factory-rol, tijdelijk: tot de AutomaatFactory van Team B bestaat.
class Voorbeeldontwerpen
{
public:
    Voorbeeldontwerpen() = delete;

    static std::unique_ptr<AutomaatOntwerp> snoepautomaat();
    static std::unique_ptr<AutomaatOntwerp> drankautomaat();
    static std::unique_ptr<AutomaatOntwerp> koffieautomaat();

private:
    using Productlijst = std::vector<std::pair<std::string, int>>; // (naam, prijs in cent)

    // Vult de vakken in volgorde en maakt het derde vak uitverkocht,
    // zodat ook die weergave te zien is.
    static void vul(AutomaatOntwerp &ontwerp, const Productlijst &producten);
};

#endif // VOORBEELDONTWERPEN_H
