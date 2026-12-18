#ifndef BRIEFGELDBETALING_H
#define BRIEFGELDBETALING_H

#include "ContanteBetaling.h"

// Team A – betalen met biljetten (€5, €10, €20, zie Biljet.h).
// Strategy: één van de inwisselbare betaalsystemen van de automaat.
// De betaallogica zit in ContanteBetaling. Biljetten gaan bij voltooien naar
// de kassa (er zijn geen biljettenbuisjes); het wisselgeld komt in munten
// uit de buisjes van Geldbeheer.
class Briefgeldbetaling final : public ContanteBetaling
{
public:
    explicit Briefgeldbetaling(Geldbeheer &geldbeheer);

    Betaalwijze getBetaalwijze() const override;

private:
    bool isGeldigeCoupure(int bedragCent) const override;
};

#endif // BRIEFGELDBETALING_H
