#ifndef NEPTERMINAL_H
#define NEPTERMINAL_H

#include "BetaalTerminal.h"

// Test double voor BetaalTerminal: geeft een vooraf ingesteld antwoord en
// houdt bij hoe vaak elke methode aangeroepen werd. Alleen voor tests.
class NepTerminal final : public BetaalTerminal
{
public:
    void setAntwoord(TerminalAntwoord antwoord);

    TerminalAntwoord autoriseer(int bedragCent) override;
    void bevestig() override;
    void annuleer() override;

    int getAantalAutorisaties() const;
    int getAantalBevestigingen() const;
    int getAantalAnnulaties() const;
    int getLaatsteBedragCent() const;

private:
    TerminalAntwoord m_antwoord = TerminalAntwoord::Goedgekeurd;
    int m_aantalAutorisaties = 0;
    int m_aantalBevestigingen = 0;
    int m_aantalAnnulaties = 0;
    int m_laatsteBedragCent = 0;
};

#endif // NEPTERMINAL_H
