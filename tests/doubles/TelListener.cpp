#include "TelListener.h"

void TelListener::automaatGewijzigd()
{
    ++m_aantal;
}

int TelListener::getAantal() const
{
    return m_aantal;
}
