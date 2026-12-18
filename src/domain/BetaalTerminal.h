#ifndef BETAALTERMINAL_H
#define BETAALTERMINAL_H

// Antwoord van de betaalterminal op een autorisatieverzoek.
enum class TerminalAntwoord
{
    Goedgekeurd,
    Geweigerd,
    SaldoTeLaag
};

// Team A – interface naar de contactloze betaalterminal (Bancontact/smartphone).
// ContactlozeBetaling kent alleen deze interface. Zo kan de echte terminal
// vervangen worden door een simulatie (demo) of een nep-terminal (tests).
class BetaalTerminal
{
public:
    virtual ~BetaalTerminal() = default;

    // Vraagt de bank om het bedrag te reserveren.
    virtual TerminalAntwoord autoriseer(int bedragCent) = 0;

    // Bevestigt de gereserveerde betaling (product is geleverd).
    virtual void bevestig() = 0;

    // Geeft de reservering vrij (klant annuleert vóór uitgifte, UC05).
    virtual void annuleer() = 0;
};

#endif // BETAALTERMINAL_H
