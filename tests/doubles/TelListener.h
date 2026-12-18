#ifndef TELLISTENER_H
#define TELLISTENER_H

#include "AutomaatListener.h"

// Test double – telt hoe vaak een AutomaatListener verwittigd werd (FR6).
class TelListener : public AutomaatListener
{
public:
    void automaatGewijzigd() override;
    int getAantal() const;

private:
    int m_aantal = 0;
};

#endif // TELLISTENER_H
