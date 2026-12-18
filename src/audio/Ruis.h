#ifndef RUIS_H
#define RUIS_H

#include "Klank.h"

// Audio – gefilterde ruis die helderder en weer doffer wordt, met een
// ratelend ritme. Klinkt als een motortje dat een biljet intrekt.
// Deterministisch (vaste seed), zodat hetzelfde deuntje altijd gelijk klinkt.
class Ruis final : public Klank
{
public:
    // helderheid: 0 (dof) .. 1 (scherp). Gooit std::invalid_argument bij
    // ongeldige waarden.
    Ruis(double duurSec,
         double volume,
         double minHelderheid,
         double maxHelderheid,
         double ratelHz,
         unsigned seed = 42);

    void mengIn(std::vector<float> &buffer, int sampleRate, double startSec) const override;
    double getDuurSec() const override;

private:
    double m_duurSec;
    double m_volume;
    double m_minHelderheid;
    double m_maxHelderheid;
    double m_ratelHz;
    unsigned m_seed;
};

#endif // RUIS_H
