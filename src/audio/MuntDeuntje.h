#ifndef MUNTDEUNTJE_H
#define MUNTDEUNTJE_H

#include "Deuntje.h"

// Audio – een munt wordt ingeworpen: metalen "kling", een kleine stuiter,
// en een doffe tik als de munt in de bak valt.
class MuntDeuntje final : public Deuntje
{
public:
    MuntDeuntje();
    std::string getNaam() const override;
};

#endif // MUNTDEUNTJE_H
