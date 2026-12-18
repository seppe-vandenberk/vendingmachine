#ifndef PRODUCTUITGIFTE_H
#define PRODUCTUITGIFTE_H

class Vak;

// Team C – geeft een product vrij. Eén implementatie per leveringssysteem:
// spiraal (snoep), lift (drank) of bereiding (koffie).
class Productuitgifte
{
public:
    virtual ~Productuitgifte() = default;

    // Kan dit vak nu geleverd worden? (FR1)
    virtual bool kanLeveren(const Vak &vak) const = 0;

    // Levert het product (UC03). Geeft false terug bij een fout;
    // de aanroeper meldt dat dan aan FoutcodeBeheer (FR3).
    virtual bool lever(Vak &vak) = 0;
};

#endif // PRODUCTUITGIFTE_H
