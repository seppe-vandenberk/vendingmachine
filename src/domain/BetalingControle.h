#ifndef BETALINGCONTROLE_H
#define BETALINGCONTROLE_H

// Team A – resultaat van AbstracteBetaling::controleer(): mag dit bedrag
// (munt, biljet of contactloze betaling) aanvaard worden, en zo niet, waarom niet?
// De UI toont op basis hiervan de juiste melding.
enum class BetalingControle
{
    Aanvaard,
    OngeldigBedrag,    // ongeldige munt/biljet, of contactloos niet het exacte bedrag
    GeenBetalingBezig, // er is geen product gekozen (start() niet aangeroepen)
    AlBetaald,         // het bedrag is al voldaan
    GepastBetalen      // FR2: hiermee kan geen wisselgeld gegeven worden
};

#endif // BETALINGCONTROLE_H
