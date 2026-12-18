#ifndef BILJETDEUNTJE_H
#define BILJETDEUNTJE_H

#include "Deuntje.h"

// Audio – een biljet wordt opgeslorpt: het ratelende motortje van de
// biljettenlezer trekt het biljet in, gevolgd door een klikje.
class BiljetDeuntje final : public Deuntje
{
public:
    BiljetDeuntje();
    std::string getNaam() const override;
};

#endif // BILJETDEUNTJE_H
