#ifndef NEPGELUIDSPELER_H
#define NEPGELUIDSPELER_H

#include "GeluidSpeler.h"

#include <string>
#include <vector>

// Test double voor GeluidSpeler: speelt niets af, maar onthoudt de namen
// van de deuntjes in de volgorde waarin ze gespeeld werden. Alleen voor tests.
class NepGeluidSpeler final : public GeluidSpeler
{
public:
    void speel(const Deuntje &deuntje) override;

    const std::vector<std::string> &getGespeeld() const;

private:
    std::vector<std::string> m_gespeeld;
};

#endif // NEPGELUIDSPELER_H
