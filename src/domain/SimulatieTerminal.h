#ifndef SIMULATIETERMINAL_H
#define SIMULATIETERMINAL_H

#include "BetaalTerminal.h"

// Team A – gesimuleerde Bancontact-terminal voor de app en demo's: er is geen
// echte terminal aangesloten. Keurt standaard alles goed; met
// setVolgendAntwoord() kan je een weigering simuleren (UC06).
class SimulatieTerminal final : public BetaalTerminal
{
public:
    // Het antwoord op de eerstvolgende autorisatie; daarna weer Goedgekeurd.
    void setVolgendAntwoord(TerminalAntwoord antwoord);

    TerminalAntwoord autoriseer(int bedragCent) override;
    void bevestig() override;
    void annuleer() override;

    bool heeftReservering() const;

private:
    TerminalAntwoord m_volgendAntwoord = TerminalAntwoord::Goedgekeurd;
    bool m_reservering = false;
};

#endif // SIMULATIETERMINAL_H
