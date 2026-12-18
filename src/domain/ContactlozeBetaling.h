#ifndef CONTACTLOZEBETALING_H
#define CONTACTLOZEBETALING_H

#include "AbstracteBetaling.h"
#include "BetaalTerminal.h"

#include <optional>
#include <vector>

// Team A – contactloos betalen met Bancontact of smartphone.
// Strategy: één van de inwisselbare betaalsystemen van de automaat.
//  UC02 betalen · UC05 annuleren · UC06 geweigerd/saldo te laag
//
// Contactloos wordt altijd het exacte bedrag betaald: er is geen wisselgeld.
// Een weigering is een normaal antwoord (geen exceptie): de betaling blijft
// bezig, zodat de klant opnieuw kan proberen of kan annuleren.
class ContactlozeBetaling final : public AbstracteBetaling
{
public:
    explicit ContactlozeBetaling(BetaalTerminal &terminal);

    // Vraagt autorisatie aan de terminal. Het resultaat staat daarna in
    // getLaatsteAntwoord(). Gooit std::invalid_argument als controleer() != Aanvaard.
    void ontvang(int bedragCent) override;
    int getOntvangenCent() const override;

    // Bevestigt de betaling bij de terminal; geeft altijd een lege lijst
    // (geen wisselgeld). Gooit std::logic_error als nog niet voldaan.
    std::vector<int> voltooi() override;

    // Geeft een eventuele reservering vrij; geeft een lege lijst (geen cash).
    std::vector<int> annuleer() override;

    BetalingControle controleer(int bedragCent) const override;
    Betaalwijze getBetaalwijze() const override;

    // Antwoord van de laatste autorisatie, of leeg als er nog geen was.
    std::optional<TerminalAntwoord> getLaatsteAntwoord() const;

private:
    void reset();

    BetaalTerminal &m_terminal; // eigendom van de Automaat
    int m_ontvangenCent = 0;
    std::optional<TerminalAntwoord> m_laatsteAntwoord;
};

#endif // CONTACTLOZEBETALING_H
