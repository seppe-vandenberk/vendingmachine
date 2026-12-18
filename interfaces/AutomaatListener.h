#ifndef AUTOMAATLISTENER_H
#define AUTOMAATLISTENER_H

// Team B – Observer: wordt verwittigd na elke wijziging aan de automaat,
// zodat de UI/configurator meteen opnieuw kan tekenen (FR6).
class AutomaatListener
{
public:
    virtual ~AutomaatListener() = default;

    virtual void automaatGewijzigd() = 0;
};

#endif // AUTOMAATLISTENER_H
