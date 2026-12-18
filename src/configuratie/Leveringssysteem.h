#ifndef LEVERINGSSYSTEEM_H
#define LEVERINGSSYSTEEM_H

// Configuratie – hoe een automaat een product levert (UC03).
// Komt overeen met de Productuitgifte-implementaties van Team C:
// Spiraal → SpiraalUitgifte (snoep), Lift → LiftUitgifte (drank),
// Bereiding → KoffieBereiding (koffie).
enum class Leveringssysteem
{
    Spiraal,
    Lift,
    Bereiding
};

#endif // LEVERINGSSYSTEEM_H
