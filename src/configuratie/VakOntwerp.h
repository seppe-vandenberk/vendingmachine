#ifndef VAKONTWERP_H
#define VAKONTWERP_H

#include <string>

// Configuratie – de geplande inhoud van één vak: welk product, aan welke prijs,
// hoeveel stuks erin passen en hoeveel er nu in zitten (UC08, UC09).
//
// Bewaakt zijn eigen geldige toestand:
//  - prijs > 0, hoogstens € 100,00 en een veelvoud van 5 cent;
//  - 1 <= capaciteit <= kMaxCapaciteit;
//  - 0 <= voorraad <= capaciteit, en geen voorraad zonder product.
// Bij ongeldige invoer gooit een methode std::invalid_argument en blijft de
// toestand ongewijzigd.
//
// Dit is het ontwerp uit de configurator; de echte FIFO-Vak is van Team B.
class VakOntwerp
{
public:
    static constexpr int kStandaardPrijsCent = 100;
    static constexpr int kMaxPrijsCent = 10000; // € 100,00
    static constexpr int kStandaardCapaciteit = 8;
    static constexpr int kMaxCapaciteit = 50;

    explicit VakOntwerp(std::string code);

    const std::string &getCode() const;
    const std::string &getProductNaam() const;
    int getPrijsCent() const;
    int getVoorraad() const;
    int getCapaciteit() const;
    bool heeftProduct() const;
    bool isUitverkocht() const; // er is een product, maar de voorraad is 0

    void wijzigProduct(const std::string &productNaam); // leeg = vak leegmaken
    void wijzigPrijs(int prijsCent);
    void wijzigCapaciteit(int capaciteit); // voorraad wordt zo nodig ingekort
    void wijzigVoorraad(int voorraad);
    void vulAan(); // UC08: tot de capaciteit; een leeg vak blijft leeg

private:
    static std::string zonderRandspaties(const std::string &tekst);

    std::string m_code;
    std::string m_productNaam;
    int m_prijsCent = kStandaardPrijsCent;
    int m_voorraad = 0;
    int m_capaciteit = kStandaardCapaciteit;
};

#endif // VAKONTWERP_H
