#ifndef LEVERINGFOUT_H
#define LEVERINGFOUT_H

#include <QString>

// Team C – gedeelde foutcodes voor UC03 en UC11.
enum class LeveringFout
{
    GeenFout,
    VakLeeg,
    UitgiftevakVol,
    SpiraalGeblokkeerd,
    LiftGeblokkeerd,
    KoelingDefect,
    IngredientOp,
    BereidingMislukt
};

inline QString leveringFoutNaarTekst(LeveringFout fout)
{
    switch (fout) {
    case LeveringFout::GeenFout:
        return QString("Geen fout");
    case LeveringFout::VakLeeg:
        return QString("Het vak is leeg");
    case LeveringFout::UitgiftevakVol:
        return QString("Het uitgiftevak is vol");
    case LeveringFout::SpiraalGeblokkeerd:
        return QString("De spiraal is geblokkeerd");
    case LeveringFout::LiftGeblokkeerd:
        return QString("De lift is geblokkeerd");
    case LeveringFout::KoelingDefect:
        return QString("De koeling is defect");
    case LeveringFout::IngredientOp:
        return QString("Een koffie-ingredient is op");
    case LeveringFout::BereidingMislukt:
        return QString("De koffiebereiding is mislukt");
    }
    return QString("Onbekende leveringsfout");
}

#endif // LEVERINGFOUT_H
