#ifndef KLANK_H
#define KLANK_H

#include <vector>

// Audio – één bouwsteen van een deuntje (een toon, ruis, een trommelslag, …).
// Een Deuntje is een compositie van klanken op verschillende tijdstippen.
class Klank
{
public:
    virtual ~Klank() = default;

    // Telt deze klank op bij de buffer (mono, samples tussen -1 en 1),
    // beginnend op startSec. Samples buiten de buffer worden genegeerd.
    virtual void mengIn(std::vector<float> &buffer, int sampleRate, double startSec) const = 0;

    virtual double getDuurSec() const = 0;
};

#endif // KLANK_H
