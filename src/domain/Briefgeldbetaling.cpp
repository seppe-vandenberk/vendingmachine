#include "Briefgeldbetaling.h"

#include "Biljet.h"

Briefgeldbetaling::Briefgeldbetaling(Geldbeheer &geldbeheer)
    : ContanteBetaling(geldbeheer)
{
}

Betaalwijze Briefgeldbetaling::getBetaalwijze() const
{
    return Betaalwijze::Biljetten;
}

bool Briefgeldbetaling::isGeldigeCoupure(int bedragCent) const
{
    for (Biljet biljet : alleBiljetten) {
        if (static_cast<int>(biljet) == bedragCent) {
            return true;
        }
    }
    return false;
}
