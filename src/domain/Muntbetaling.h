#ifndef MUNTBETALING_H
#define MUNTBETALING_H

#include "Betaling.h"
#include "Geldbeheer.h"

#include <vector>

// Resultaat van Muntbetaling::controleer(): mag deze munt aanvaard worden,
// en zo niet, waarom niet? De UI toont op basis hiervan de juiste melding.
enum class MuntControle
{
    Aanvaard,
    OngeldigeMunt,     // geen geldige euromunt → meteen teruggeven
    GeenBetalingBezig, // er is geen product gekozen (start() niet aangeroepen)
    AlBetaald,         // het bedrag is al voldaan
    GepastBetalen      // FR2: met deze munt kan geen wisselgeld gegeven worden
};

// Team A – betalen met munten (Strategy: implementeert Betaling).
//  UC02 betalen · UC04 wisselgeld · UC05 annuleren · UC06 te weinig geld
//  FR2 gepast betalen · FR4 exact de ingeworpen munten terug bij annuleren
//
// De ingeworpen munten blijven in een tussenbak (escrow) tot de betaling
// voltooid is. Pas dan gaan ze naar Geldbeheer (buisjes of kassa).
class Muntbetaling : public Betaling
{
public:
    explicit Muntbetaling(Geldbeheer &geldbeheer);

    // Betaling
    void start(int teBetalenCent) override;
    void ontvang(int bedragCent) override; // gooit als controleer() != Aanvaard
    int getOntvangenCent() const override;
    bool isVoldaan() const override;
    int getResterendCent() const override;
    std::vector<int> voltooi() override;
    std::vector<int> annuleer() override;

    // Vraag vóór ontvang() of een munt aanvaard wordt. Niet aanvaard →
    // de munt gaat meteen terug naar de klant.
    MuntControle controleer(int bedragCent) const;

    bool isBezig() const;
    int getTeBetalenCent() const;

private:
    static bool isGeldigeMunt(int bedragCent);
    void reset();

    Geldbeheer &m_geldbeheer;  // eigendom van de Automaat
    std::vector<int> m_escrow; // exact de ingeworpen munten, in volgorde
    int m_teBetalenCent = 0;
    bool m_bezig = false;
};

#endif // MUNTBETALING_H
