#ifndef PRODUCTSPRITES_H
#define PRODUCTSPRITES_H

#include "Pixelsprite.h"

#include <string>

// UI – pixel-art voor elk product in het assortiment (snoep, drank, koffie).
// Vorm hangt af van het producttype (reep, blik, fles, kop); de kleur van het
// product zelf. Onbekende productnamen krijgen een grijs blik.
//
// Geen Qt-logica hier: de vormen staan als tekst in Productsprites.cpp.
class Productsprites
{
public:
    Productsprites() = delete;

    static Pixelsprite voorProduct(const std::string &productNaam);
};

#endif // PRODUCTSPRITES_H
