#ifndef AKKOORDDEUNTJE_H
#define AKKOORDDEUNTJE_H

#include "Deuntje.h"

// Audio – contactloze betaling goedgekeurd: twee heldere, stijgende piepjes,
// zoals bij een betaalterminal.
class AkkoordDeuntje final : public Deuntje
{
public:
    AkkoordDeuntje();
    std::string getNaam() const override;
};

#endif // AKKOORDDEUNTJE_H
