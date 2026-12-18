#ifndef GELDBEHEER_H
#define GELDBEHEER_H

#include "Munt.h"
#include "Wisselgeld.h"

#include <map>
#include <vector>

// Team A – beheert het geld in de automaat:
//  - wisselgeldbuisjes: één per munt, met een maximale capaciteit;
//  - kassa: geld dat niet in een buisje past (volle buisjes, biljetten).
// UC04 (wisselgeld geven), UC10 (kassa legen, buisjes aanvullen), FR2 (gepast betalen).
//
// Eigendom: de Automaat bezit één Geldbeheer; de betaalsystemen krijgen
// er een referentie naar (compositie, geen overerving).
class Geldbeheer
{
public:
    explicit Geldbeheer(int capaciteitPerBuisje = 50);

    // FR2: kan dit bedrag teruggegeven worden als eerst extraMunten
    // (bv. de munten van de huidige klant) in de buisjes gestort zijn?
    bool kanWisselgeldGeven(int bedragCent, const std::vector<int> &extraMunten = {}) const;

    // Stort munten/biljetten: in het buisje als er plaats is, anders in de kassa.
    void stort(const std::vector<int> &coupures);

    // UC04: haalt het wisselgeld uit de buisjes. Gooit std::runtime_error als
    // het niet kan; controleer daarom eerst met kanWisselgeldGeven().
    std::vector<int> geefWisselgeld(int bedragCent);

    // UC10: buisje aanvullen. Gooit std::invalid_argument bij een ongeldig
    // aantal of als de capaciteit overschreden zou worden.
    void vulBuisjeAan(Munt munt, int aantal);

    // UC10: kassa legen. Geeft de inhoud terug (coupure in cent → aantal).
    std::map<int, int> legeKassa();

    int getAantalInBuisje(Munt munt) const;
    int getCapaciteitPerBuisje() const;
    int getKassaTotaalCent() const;

private:
    // Buisjes zoals ze zouden zijn na het storten van de gegeven munten.
    std::map<int, int> buisjesNaStorting(const std::vector<int> &coupures) const;

    std::map<int, int> m_buisjes; // munt in cent → aantal
    std::map<int, int> m_kassa;   // coupure in cent → aantal
    int m_capaciteitPerBuisje;
    Wisselgeld m_wisselgeld;
};

#endif // GELDBEHEER_H
