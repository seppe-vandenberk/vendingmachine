#ifndef NEPACHTERGRONDSPELER_H
#define NEPACHTERGRONDSPELER_H

#include "AchtergrondSpeler.h"

// Test double voor AchtergrondSpeler: speelt niets af, maar onthoudt of hij
// bezig is, met welk volume en hoe vaak hij gestart werd. Alleen voor tests.
class NepAchtergrondSpeler final : public AchtergrondSpeler
{
public:
    explicit NepAchtergrondSpeler(double volume = 0.12);

    void start(const Deuntje &deuntje) override;
    void stop() override;
    bool isBezig() const override;
    void zetVolume(double volume) override;
    double getVolume() const override;

    int getAantalStarts() const;

private:
    double m_volume;
    bool m_bezig = false;
    int m_aantalStarts = 0;
};

#endif // NEPACHTERGRONDSPELER_H
