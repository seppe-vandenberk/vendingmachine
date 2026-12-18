#ifndef AFMELDENDELISTENER_H
#define AFMELDENDELISTENER_H

#include "AutomaatListener.h"

class AutomaatOntwerp;

// Test double – meldt zich aan bij een AutomaatOntwerp en meldt zich bij de
// eerste verwittiging meteen weer af. Zo test je dat het ontwerp veilig
// blijft als een listener zich tijdens het verwittigen afmeldt (FR6).
class AfmeldendeListener : public AutomaatListener
{
public:
    explicit AfmeldendeListener(AutomaatOntwerp &ontwerp);

    void automaatGewijzigd() override;
    int getAantal() const;

private:
    AutomaatOntwerp &m_ontwerp;
    int m_aantal = 0;
};

#endif // AFMELDENDELISTENER_H
