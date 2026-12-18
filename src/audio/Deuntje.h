#ifndef DEUNTJE_H
#define DEUNTJE_H

#include "Klank.h"

#include <memory>
#include <string>
#include <vector>

// Audio – een kort geluidsfragment, samengesteld uit klanken op verschillende
// tijdstippen (Composite). Elke subklasse componeert in haar constructor
// haar eigen deuntje met voegToe().
class Deuntje
{
public:
    virtual ~Deuntje() = default;
    Deuntje(const Deuntje &) = delete;
    Deuntje &operator=(const Deuntje &) = delete;

    // Rendert het deuntje naar mono samples tussen -1 en 1.
    // Gooit std::invalid_argument bij een sampleRate <= 0.
    std::vector<float> genereer(int sampleRate) const;

    double getDuurSec() const;

    virtual std::string getNaam() const = 0;

protected:
    Deuntje() = default;

    void voegToe(double startSec, std::unique_ptr<Klank> klank);

private:
    struct Plaatsing
    {
        double startSec;
        std::unique_ptr<Klank> klank;
    };

    std::vector<Plaatsing> m_klanken;
};

#endif // DEUNTJE_H
