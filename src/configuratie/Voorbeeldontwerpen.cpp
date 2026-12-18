#include "Voorbeeldontwerpen.h"

#include <algorithm>

std::unique_ptr<AutomaatOntwerp> Voorbeeldontwerpen::snoepautomaat()
{
    auto ontwerp = std::make_unique<AutomaatOntwerp>("Snoepautomaat", Leveringssysteem::Spiraal,
                                                     0xC0392B, 4, 4);
    vul(*ontwerp, {{"Mars", 120}, {"Twix", 120}, {"Snickers", 130}, {"M&M's", 150},
                   {"Haribo", 140}, {"KitKat", 120}, {"Bounty", 130}, {"Lion", 120},
                   {"Chips paprika", 180}, {"Chips zout", 180}, {"Popcorn", 160}, {"Tuc", 150},
                   {"Balisto", 110}, {"Leo", 100}, {"Kinder Bueno", 170}, {"Skittles", 150}});
    return ontwerp;
}

std::unique_ptr<AutomaatOntwerp> Voorbeeldontwerpen::drankautomaat()
{
    auto ontwerp = std::make_unique<AutomaatOntwerp>("Drankautomaat", Leveringssysteem::Lift,
                                                     0x1F6FB2, 3, 4);
    vul(*ontwerp, {{"Cola", 200}, {"Cola Zero", 200}, {"Fanta", 190}, {"Sprite", 190},
                   {"Ice Tea", 210}, {"Water", 150}, {"Spa Rood", 160}, {"Red Bull", 280},
                   {"Aquarius", 230}, {"Minute Maid", 220}, {"Fristi", 180}, {"Cécémel", 190}});
    return ontwerp;
}

std::unique_ptr<AutomaatOntwerp> Voorbeeldontwerpen::koffieautomaat()
{
    auto ontwerp = std::make_unique<AutomaatOntwerp>("Koffieautomaat", Leveringssysteem::Bereiding,
                                                     0x6B4226, 2, 3);
    ontwerp->zetKoffieOpties(true);
    vul(*ontwerp, {{"Espresso", 150}, {"Lungo", 160}, {"Cappuccino", 210},
                   {"Latte", 220}, {"Chocolade", 190}, {"Thee", 140}});
    return ontwerp;
}

void Voorbeeldontwerpen::vul(AutomaatOntwerp &ontwerp, const Productlijst &producten)
{
    const std::size_t aantal = std::min(producten.size(), ontwerp.getVakken().size());
    for (std::size_t i = 0; i < aantal; ++i) {
        const std::string code = ontwerp.getVakken()[i].getCode();
        ontwerp.wijzigProduct(code, producten[i].first);
        ontwerp.wijzigPrijs(code, producten[i].second);
        ontwerp.vulAan(code);
    }
    if (aantal > 2)
        ontwerp.wijzigVoorraad(ontwerp.getVakken()[2].getCode(), 0);
}
