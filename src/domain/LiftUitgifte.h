#ifndef LIFTUITGIFTE_H
#define LIFTUITGIFTE_H

#include "BasisUitgifte.h"

// Team C – leveringssysteem voor een drankautomaat (Strategy: Productuitgifte).
// UC03 product ontvangen · FR1 kanLeveren · FR3 foutstatus bij lift- of koelingsdefect.
class LiftUitgifte final : public BasisUitgifte
{
public:
    explicit LiftUitgifte(double maxTemperatuurC = 8.0, double minTemperatuurC = 0.0);
    ~LiftUitgifte() override = default;

    bool isLiftGeblokkeerd() const;
    void setLiftGeblokkeerd(bool geblokkeerd);

    bool isKoelingOk() const;
    void setKoelingOk(bool ok);

    double getTemperatuur() const;
    void setTemperatuur(double temperatuurC);
    double getMinTemperatuur() const;
    double getMaxTemperatuur() const;

protected:
    LeveringFout controleerLevering(const Vak &vak) const override;

private:
    bool m_liftGeblokkeerd = false;
    bool m_koelingOk = true;
    double m_minTemperatuurC = 0.0;
    double m_maxTemperatuurC = 8.0;
    double m_temperatuurC = 4.0;
};

#endif // LIFTUITGIFTE_H
