#ifndef SPIRAALUITGIFTE_H
#define SPIRAALUITGIFTE_H

#include "BasisUitgifte.h"

// Team C – leveringssysteem voor een snoepautomaat (Strategy: Productuitgifte).
// UC03 product ontvangen · FR1 kanLeveren · FR3 foutstatus bij geblokkeerde spiraal.
class SpiraalUitgifte final : public BasisUitgifte
{
public:
    SpiraalUitgifte() = default;
    ~SpiraalUitgifte() override = default;

    bool isSpiraalGeblokkeerd() const;
    void setSpiraalGeblokkeerd(bool geblokkeerd);

protected:
    LeveringFout controleerLevering(const Vak &vak) const override;

private:
    bool m_spiraalGeblokkeerd = false;
};

#endif // SPIRAALUITGIFTE_H
