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

    // Intensiteit van de muziek: 0 (stil) .. 1 (vol). Werkt ook tijdens het
    // afspelen. Gooit std::invalid_argument daarbuiten.
    virtual void zetVolume(double volume) = 0;
    virtual double getVolume() const = 0;
};

#endif // ACHTERGRONDSPELER_H
