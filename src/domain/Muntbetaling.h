#ifndef MUNTBETALING_H
#define MUNTBETALING_H

#include "ContanteBetaling.h"

// Team A – betalen met munten (5c t.e.m. €2, zie Munt.h).
// Strategy: één van de inwisselbare betaalsystemen van de automaat.
// De betaallogica zit in ContanteBetaling.
class Muntbetaling final : public ContanteBetaling
{
public:
    explicit Muntbetaling(Geldbeheer &geldbeheer);

    Betaalwijze getBetaalwijze() const override;

private:
    bool isGeldigeCoupure(int bedragCent) const override;
};

#endif // MUNTBETALING_H
