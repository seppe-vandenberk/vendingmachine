#ifndef MUNT_H
#define MUNT_H

#include <array>

// Team A – de munten die de automaat aanvaardt. De waarde van elke enum is
// het bedrag in eurocent, dus static_cast<int>(Munt::Euro1) == 100.
enum class Munt : int
{
    Cent5 = 5,
    Cent10 = 10,
    Cent20 = 20,
    Cent50 = 50,
    Euro1 = 100,
    Euro2 = 200
};

// Alle munten, van klein naar groot (één wisselgeldbuisje per munt).
inline constexpr std::array<Munt, 6> alleMunten{
    Munt::Cent5, Munt::Cent10, Munt::Cent20, Munt::Cent50, Munt::Euro1, Munt::Euro2
};

#endif // MUNT_H
