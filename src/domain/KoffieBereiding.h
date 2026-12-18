#ifndef KOFFIEBEREIDING_H
#define KOFFIEBEREIDING_H

#include "BasisUitgifte.h"
#include "KoffieOpties.h"

#include <string>

// Team C – UC03/UC07; bereidt koffie en verbruikt ingrediënten via
// hetzelfde strategiecontract (Productuitgifte / BasisUitgifte) als spiraal en lift.
class KoffieBereiding final : public BasisUitgifte
{
public:
    static constexpr int kBasisWaterMl = 200;
    static constexpr int kBasisBonenGram = 8;
    static constexpr int kMelkPerNiveauMl = 50;
    static constexpr int kSuikerPerNiveauGram = 5;

    KoffieBereiding() = default;
    ~KoffieBereiding() override = default;

    void setOpties(const KoffieOpties &opties);
    const KoffieOpties &getOpties() const;

    bool isZetgroepDefect() const;
    void setZetgroepDefect(bool defect);

    // UC08: ingrediëntenvoorraad instellen of bijvullen (gooit std::invalid_argument bij < 0)
    void vulIngredienten(int waterMl, int bonenGram, int melkMl, int suikerGram);
    void voegIngredientenToe(int waterMl, int bonenGram, int melkMl, int suikerGram);

    int getWaterMl() const;
    int getBonenGram() const;
    int getMelkMl() const;
    int getSuikerGram() const;

protected:
    LeveringFout controleerLevering(const Vak &vak) const override;
    std::string haalProductOp(Vak &vak) override;

private:
    bool heeftBenodigdeIngredienten(const KoffieOpties &opties) const;
    void verbruikIngredienten(const KoffieOpties &opties);

    int m_waterMl = 1000;
    int m_bonenGram = 100;
    int m_melkMl = 500;
    int m_suikerGram = 250;
    bool m_zetgroepDefect = false;
    KoffieOpties m_opties;
};

#endif // KOFFIEBEREIDING_H
