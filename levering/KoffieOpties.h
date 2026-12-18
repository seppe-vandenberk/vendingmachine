#ifndef KOFFIEOPTIES_H
#define KOFFIEOPTIES_H

#include <QString>

// Team C – UC07; bevat supplementkeuzes voor koffie zonder Qt UI-afhankelijkheid.
class KoffieOpties
{
public:
    KoffieOpties(int melkNiveau = 0, int suikerNiveau = 0);

    int getMelkNiveau() const;
    void setMelkNiveau(int niveau);
    int getSuikerNiveau() const;
    void setSuikerNiveau(int niveau);

    int berekenMeerprijsCent() const;
    QString omschrijving() const;

private:
    int m_melkNiveau;
    int m_suikerNiveau;
    int m_meerprijsCentPerEenheid = 25;
};

#endif // KOFFIEOPTIES_H
