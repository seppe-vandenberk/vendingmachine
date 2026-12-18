#ifndef BETALINGGELUIDEN_H
#define BETALINGGELUIDEN_H

#include "BetalingListener.h"
#include "Deuntje.h"
#include "GeluidSpeler.h"

#include <map>
#include <memory>

// Audio – luistert naar een betaling (Observer) en speelt het passende deuntje:
//  - munt ingeworpen        → MuntDeuntje
//  - biljet ingetrokken     → BiljetDeuntje
//  - contactloos akkoord    → AkkoordDeuntje
//  - betaling gelukt        → SuccesDeuntje (met BAM BAM)
//
// Gebruik: betaling.voegListenerToe(betalingGeluiden);
class BetalingGeluiden final : public BetalingListener
{
public:
    explicit BetalingGeluiden(GeluidSpeler &speler);

    void bedragOntvangen(Betaalwijze wijze, int bedragCent) override;
    void betalingVoltooid(Betaalwijze wijze) override;

private:
    GeluidSpeler &m_speler; // geen eigenaar
    std::map<Betaalwijze, std::unique_ptr<Deuntje>> m_ontvangstDeuntjes;
    std::unique_ptr<Deuntje> m_succesDeuntje;
};

#endif // BETALINGGELUIDEN_H
