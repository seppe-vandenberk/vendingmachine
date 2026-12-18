#ifndef ACHTERGRONDSPELER_H
#define ACHTERGRONDSPELER_H

class Deuntje;

// Audio – interface voor een speler die één deuntje eindeloos en zacht
// herhaalt (achtergrondmuziek). Los van GeluidSpeler, zodat de muziek de
// wachtrij van de betaalgeluiden nooit blokkeert.
class AchtergrondSpeler
{
public:
    virtual ~AchtergrondSpeler() = default;

    // Start (of herstart) het deuntje in een lus.
    virtual void start(const Deuntje &deuntje) = 0;
    virtual void stop() = 0;
    virtual bool isBezig() const = 0;
};

#endif // ACHTERGRONDSPELER_H
