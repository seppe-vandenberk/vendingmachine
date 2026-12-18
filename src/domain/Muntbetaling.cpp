#include "Muntbetaling.h"

#include "Munt.h"

Muntbetaling::Muntbetaling(Geldbeheer &geldbeheer)
    : ContanteBetaling(geldbeheer)
{
}

Betaalwijze Muntbetaling::getBetaalwijze() const
{
    return Betaalwijze::Munten;
}

bool Muntbetaling::isGeldigeCoupure(int bedragCent) const
{
    for (Munt munt : alleMunten) {
        if (static_cast<int>(munt) == bedragCent) {
            return true;
        }
    }
    return false;
}
