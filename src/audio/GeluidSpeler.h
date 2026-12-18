#ifndef GELUIDSPELER_H
#define GELUIDSPELER_H

class Deuntje;

// Audio – interface voor iets dat deuntjes kan afspelen.
// In de app: QtGeluidSpeler (Qt Multimedia). In de tests: NepGeluidSpeler.
class GeluidSpeler
{
public:
    virtual ~GeluidSpeler() = default;

    // Speelt het deuntje af. Komt er een nieuw deuntje terwijl er nog één
    // speelt, dan wordt het achteraan in de wachtrij gezet.
    virtual void speel(const Deuntje &deuntje) = 0;
};

#endif // GELUIDSPELER_H
