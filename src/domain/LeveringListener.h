#ifndef LEVERINGLISTENER_H
#define LEVERINGLISTENER_H

#include "LeveringFout.h"

#include <string>

// Team C – Observer-interface voor leveringsgebeurtenissen in zuiver C++ (AGENTS.md 2.7).
// Maakt het mogelijk dat een controller/UI-brug of FoutcodeBeheer
// automatisch bericht krijgt bij productuitgifte of fouten, zonder Qt in het domein.
class LeveringListener
{
public:
    virtual ~LeveringListener() = default;

    virtual void onProductGeleverd(const std::string &vakCode,
                                   const std::string &productNaam) = 0;
    virtual void onLeveringMislukt(LeveringFout fout,
                                   const std::string &omschrijving) = 0;
};

#endif // LEVERINGLISTENER_H
