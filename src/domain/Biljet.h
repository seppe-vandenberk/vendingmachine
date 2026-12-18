#ifndef BILJET_H
#define BILJET_H

#include <array>

// Team A – de biljetten die de automaat aanvaardt. De waarde van elke enum is
// het bedrag in eurocent, dus static_cast<int>(Biljet::Euro5) == 500.
enum class Biljet : int
{
    Euro5 = 500,
    Euro10 = 1000,
    Euro20 = 2000
};

// Alle biljetten, van klein naar groot.
inline constexpr std::array<Biljet, 3> alleBiljetten{
    Biljet::Euro5, Biljet::Euro10, Biljet::Euro20
};

#endif // BILJET_H
