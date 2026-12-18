#include "LiftUitgifte.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

LiftUitgifte::LiftUitgifte(double maxTemperatuurC, double minTemperatuurC)
    : m_minTemperatuurC(minTemperatuurC)
    , m_maxTemperatuurC(maxTemperatuurC)
{
    if (!std::isfinite(minTemperatuurC) || !std::isfinite(maxTemperatuurC)
        || minTemperatuurC > maxTemperatuurC) {
        throw std::invalid_argument("LiftUitgifte: ongeldig temperatuurbereik");
    }
    m_temperatuurC = std::clamp(4.0, m_minTemperatuurC, m_maxTemperatuurC);
}

bool LiftUitgifte::isLiftGeblokkeerd() const
{
    return m_liftGeblokkeerd;
}

void LiftUitgifte::setLiftGeblokkeerd(bool geblokkeerd)
{
    m_liftGeblokkeerd = geblokkeerd;
}

bool LiftUitgifte::isKoelingOk() const
{
    return m_koelingOk
           && std::isfinite(m_temperatuurC)
           && (m_temperatuurC >= m_minTemperatuurC)
           && (m_temperatuurC <= m_maxTemperatuurC);
}

void LiftUitgifte::setKoelingOk(bool ok)
{
    m_koelingOk = ok;
}

double LiftUitgifte::getTemperatuur() const
{
    return m_temperatuurC;
}

void LiftUitgifte::setTemperatuur(double temperatuurC)
{
    if (!std::isfinite(temperatuurC)) {
        throw std::invalid_argument("LiftUitgifte: temperatuur moet een eindig getal zijn");
    }
    m_temperatuurC = temperatuurC;
}

double LiftUitgifte::getMinTemperatuur() const
{
    return m_minTemperatuurC;
}

double LiftUitgifte::getMaxTemperatuur() const
{
    return m_maxTemperatuurC;
}

LeveringFout LiftUitgifte::controleerLevering(const Vak &vak) const
{
    if (m_liftGeblokkeerd) {
        return LeveringFout::LiftGeblokkeerd;
    }
    if (!isKoelingOk()) {
        return LeveringFout::KoelingDefect;
    }
    return controleerBasisVoorwaarden(vak);
}
