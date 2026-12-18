#ifndef BETALING_H
#define BETALING_H

#include <vector>

// Team A – gemeenschappelijk contract voor alle betaalwijzen
// (Muntbetaling, Briefgeldbetaling, ContactlozeBetaling).
// Alle bedragen in eurocent (int), nooit als double.
class Betaling
{
public:
    virtual ~Betaling() = default;

    // Start een nieuwe betaling voor het gegeven bedrag (UC02).
    virtual void start(int teBetalenCent) = 0;

    // Verwerk een ingeworpen munt/biljet of een contactloze betaling.
    virtual void ontvang(int bedragCent) = 0;

    virtual int getOntvangenCent() const = 0;
    virtual bool isVoldaan() const = 0;

    // Nog te betalen bedrag (UC06).
    virtual int getResterendCent() const = 0;

    // Rondt de betaling af en geeft het wisselgeld terug
    // als lijst van munten/biljetten in cent (UC04).
    virtual std::vector<int> voltooi() = 0;

    // Annuleert de betaling en geeft exact het ingeworpen geld terug (UC05, FR4).
    virtual std::vector<int> annuleer() = 0;
};

#endif // BETALING_H
