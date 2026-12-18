#ifndef KOFFIEOPTIES_H
#define KOFFIEOPTIES_H

#include <string>

// Team C – UC07; bevat supplementkeuzes (melk, suiker) voor koffie in zuiver C++ (AGENTS.md 2.7).
// Bewaakt geldige niveaus en berekent de meerprijs altijd in gehele eurocenten (int).
class KoffieOpties
{
public:
    static constexpr int kMinNiveau = 0;
    static constexpr int kMaxMelkNiveau = 2;
    static constexpr int kMaxSuikerNiveau = 3;
    static constexpr int kStandaardMeerprijsCentPerEenheid = 25;

    KoffieOpties(int melkNiveau = 0,
                 int suikerNiveau = 0,
                 int meerprijsCentPerEenheid = kStandaardMeerprijsCentPerEenheid);

    int getMelkNiveau() const;
    void setMelkNiveau(int niveau);

    int getSuikerNiveau() const;
    void setSuikerNiveau(int niveau);

    int getMeerprijsCentPerEenheid() const;
    bool heeftSupplementen() const;

    int berekenMeerprijsCent() const;
    std::string omschrijving() const;
    std::string omschrijving(const std::string &productNaam) const;

private:
    int m_melkNiveau = 0;
    int m_suikerNiveau = 0;
    int m_meerprijsCentPerEenheid = kStandaardMeerprijsCentPerEenheid;
};

#endif // KOFFIEOPTIES_H
