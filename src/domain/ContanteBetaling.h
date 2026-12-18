#ifndef CONTANTEBETALING_H
#define CONTANTEBETALING_H

#include "AbstracteBetaling.h"
#include "Geldbeheer.h"

#include <vector>

// Team A – betalen met cash (munten of biljetten).
//  UC02 betalen · UC04 wisselgeld · UC05 annuleren · UC06 te weinig geld
//  FR2 gepast betalen · FR4 exact het ingeworpen geld terug bij annuleren
//
// Template Method: deze klasse regelt de hele betaling; subklassen bepalen
// alleen welke coupures geldig zijn (isGeldigeCoupure).
//
// Het ingeworpen geld blijft in een tussenbak (escrow) tot de betaling
// voltooid is. Pas dan gaat het naar Geldbeheer (buisjes of kassa).
class ContanteBetaling : public AbstracteBetaling
{
public:
    // Gooit std::invalid_argument als controleer() != Aanvaard.
    void ontvang(int bedragCent) override;
    int getOntvangenCent() const override;

    // Stort het ingeworpen geld en geeft het wisselgeld terug (UC04).
    // Gooit std::logic_error als de betaling nog niet voldaan is.
    std::vector<int> voltooi() override;

    // Geeft exact het ingeworpen geld terug (UC05, FR4).
    std::vector<int> annuleer() override;

    BetalingControle controleer(int bedragCent) const override;

protected:
    explicit ContanteBetaling(Geldbeheer &geldbeheer);

private:
    // Hook voor de subklassen: munt of biljet?
    virtual bool isGeldigeCoupure(int bedragCent) const = 0;

    Geldbeheer &m_geldbeheer;  // eigendom van de Automaat
    std::vector<int> m_escrow; // exact het ingeworpen geld, in volgorde
};

#endif // CONTANTEBETALING_H
