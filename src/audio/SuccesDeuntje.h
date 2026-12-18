#ifndef SUCCESDEUNTJE_H
#define SUCCESDEUNTJE_H

#include "Deuntje.h"

// Audio – de betaling is gelukt: een eigen vrolijk popdeuntje (G-groot,
// 140 BPM) met melodie, bas en drums, afgesloten met twee keer BAM BAM.
class SuccesDeuntje final : public Deuntje
{
public:
    SuccesDeuntje();
    std::string getNaam() const override;

private:
    static constexpr double bpm = 140.0;
    static constexpr double achtsteSec = 60.0 / bpm / 2.0;

    void voegMelodieToe();
    void voegBasToe();
    void voegDrumsToe();
    void voegBamBamToe();

    // Speelt een noot (MIDI) op positie/lengte in achtsten.
    void voegNootToe(int midiNoot, int startAchtste, int lengteAchtsten);
};

#endif // SUCCESDEUNTJE_H
