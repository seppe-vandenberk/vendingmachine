#ifndef LEVERINGFOUT_H
#define LEVERINGFOUT_H

// Team C – foutstatussen bij productlevering (UC03, FR3, UC11).
// Geeft de reden terug waarom kanLeveren() of lever() false retourneert,
// zodat de aanroeper dit kan melden aan FoutcodeBeheer.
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

#endif // LEVERINGFOUT_H
