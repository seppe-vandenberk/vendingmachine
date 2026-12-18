#include "KoffieBereiding.h"

#include "Vak.h"

#include <stdexcept>

void KoffieBereiding::setOpties(const KoffieOpties &opties)
{
    m_opties = opties;
}

const KoffieOpties &KoffieBereiding::getOpties() const
{
    return m_opties;
}

bool KoffieBereiding::isZetgroepDefect() const
{
    return m_zetgroepDefect;
}

void KoffieBereiding::setZetgroepDefect(bool defect)
{
    m_zetgroepDefect = defect;
}

void KoffieBereiding::vulIngredienten(int waterMl, int bonenGram, int melkMl, int suikerGram)
{
    if (waterMl < 0 || bonenGram < 0 || melkMl < 0 || suikerGram < 0) {
        throw std::invalid_argument(
            "KoffieBereiding: ingredienthoeveelheden mogen niet negatief zijn");
    }
    m_waterMl = waterMl;
    m_bonenGram = bonenGram;
    m_melkMl = melkMl;
    m_suikerGram = suikerGram;
}

void KoffieBereiding::voegIngredientenToe(int waterMl, int bonenGram, int melkMl, int suikerGram)
{
    if (waterMl < 0 || bonenGram < 0 || melkMl < 0 || suikerGram < 0) {
        throw std::invalid_argument(
            "KoffieBereiding: toegevoegde ingredienten mogen niet negatief zijn");
    }
    m_waterMl += waterMl;
    m_bonenGram += bonenGram;
    m_melkMl += melkMl;
    m_suikerGram += suikerGram;
}

int KoffieBereiding::getWaterMl() const
{
    return m_waterMl;
}

int KoffieBereiding::getBonenGram() const
{
    return m_bonenGram;
}

int KoffieBereiding::getMelkMl() const
{
    return m_melkMl;
}

int KoffieBereiding::getSuikerGram() const
{
    return m_suikerGram;
}

LeveringFout KoffieBereiding::controleerLevering(const Vak &vak) const
{
    if (m_zetgroepDefect) {
        return LeveringFout::BereidingMislukt;
    }
    const LeveringFout basisFout = controleerBasisVoorwaarden(vak);
    if (basisFout != LeveringFout::GeenFout) {
        return basisFout;
    }
    if (!heeftBenodigdeIngredienten(m_opties)) {
        return LeveringFout::IngredientOp;
    }
    return LeveringFout::GeenFout;
}

std::string KoffieBereiding::haalProductOp(Vak &vak)
{
    const std::string product = vak.neemVolgendProduct();
    if (product.empty()) {
        return {};
    }
    verbruikIngredienten(m_opties);
    return m_opties.omschrijving(product);
}

bool KoffieBereiding::heeftBenodigdeIngredienten(const KoffieOpties &opties) const
{
    const int nodigMelk = opties.getMelkNiveau() * kMelkPerNiveauMl;
    const int nodigSuiker = opties.getSuikerNiveau() * kSuikerPerNiveauGram;
    return m_waterMl >= kBasisWaterMl
           && m_bonenGram >= kBasisBonenGram
           && m_melkMl >= nodigMelk
           && m_suikerGram >= nodigSuiker;
}

void KoffieBereiding::verbruikIngredienten(const KoffieOpties &opties)
{
    m_waterMl -= kBasisWaterMl;
    m_bonenGram -= kBasisBonenGram;
    m_melkMl -= opties.getMelkNiveau() * kMelkPerNiveauMl;
    m_suikerGram -= opties.getSuikerNiveau() * kSuikerPerNiveauGram;
}
