#ifndef ACHTERGRONDMUZIEK_H
#define ACHTERGRONDMUZIEK_H

#include "Deuntje.h"

// Audio – rustige achtergrondmuziek in "liftmuziek"-stijl: een eigen loop van
// 4 maten (80 BPM) met zachte akkoorden (Fmaj7 – Em7 – Dm7 – Cmaj7), een
// rustige bas en een vibrafoonachtige melodie. Alle klanken zijn uitgestorven
// vóór het einde, zodat de loop naadloos herhaald kan worden.
class AchtergrondMuziek final : public Deuntje
{
public:
    static constexpr double bpm = 80.0;
    static constexpr double telSec = 60.0 / bpm;
    static constexpr double maatSec = 4 * telSec;
    static constexpr double loopSec = 4 * maatSec; // 12 seconden

    AchtergrondMuziek();
    std::string getNaam() const override;

private:
    void voegAkkoordenToe();
    void voegBasToe();
    void voegMelodieToe();
};

#endif // ACHTERGRONDMUZIEK_H
