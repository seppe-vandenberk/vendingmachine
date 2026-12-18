#include "SpiraalUitgifte.h"

bool SpiraalUitgifte::isSpiraalGeblokkeerd() const
{
    return m_spiraalGeblokkeerd;
}

void SpiraalUitgifte::setSpiraalGeblokkeerd(bool geblokkeerd)
{
    m_spiraalGeblokkeerd = geblokkeerd;
}

LeveringFout SpiraalUitgifte::controleerLevering(const Vak &vak) const
{
    if (m_spiraalGeblokkeerd) {
        return LeveringFout::SpiraalGeblokkeerd;
    }
    return controleerBasisVoorwaarden(vak);
}
