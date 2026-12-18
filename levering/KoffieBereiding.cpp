#include "KoffieBereiding.h"
#include "Vak.h"

#include <stdexcept>

namespace {
constexpr int basisWaterMl = 200;
constexpr int basisBonenGram = 8;
constexpr int melkPerNiveauMl = 50;
constexpr int suikerPerNiveauGram = 5;
}

KoffieBereiding::KoffieBereiding(QObject *parent)
    : QObject(parent)
    , m_waterMl(1000)
    , m_bonenGram(100)
    , m_melkMl(500)
    , m_suikerGram(250)
{
}

bool KoffieBereiding::kanLeveren(const Vak &vak) const
{
    return controleerLevering(vak) == LeveringFout::GeenFout;
}

bool KoffieBereiding::lever(Vak &vak)
{
    const LeveringFout fout = controleerLevering(vak);
    if (fout != LeveringFout::GeenFout) {
        meldFout(fout);
        return false;
    }

    const QString vakCode = vak.getCode();
    const QString productNaam = vak.neemVolgendProduct();
    verbruikIngredienten(m_opties);

    emit koffieBereid(productNaam, m_opties);
    emit productGeleverd(vakCode, m_opties.omschrijving().isEmpty()
                                       ? productNaam
                                       : QString("%1 - %2").arg(productNaam, m_opties.omschrijving()));
    return true;
}

void KoffieBereiding::setOpties(const KoffieOpties &opties)
{
    m_opties = opties;
}

KoffieOpties KoffieBereiding::getOpties() const
{
    return m_opties;
}

bool KoffieBereiding::isZetgroepDefect() const
{
    return m_zetgroepDefect;
}

void KoffieBereiding::vulIngredienten(int waterMl, int bonenGram,
                                      int melkMl, int suikerGram)
{
    if (waterMl < 0 || bonenGram < 0 || melkMl < 0 || suikerGram < 0) {
        throw std::invalid_argument("KoffieBereiding: ingredienthoeveelheden mogen niet negatief zijn");
    }
    m_waterMl = waterMl;
    m_bonenGram = bonenGram;
    m_melkMl = melkMl;
    m_suikerGram = suikerGram;
}

void KoffieBereiding::setZetgroepDefect(bool defect)
{
    m_zetgroepDefect = defect;
}

void KoffieBereiding::setUitgiftevakVol(bool vol)
{
    m_uitgiftevakVol = vol;
}

LeveringFout KoffieBereiding::controleerLevering(const Vak &vak) const
{
    if (!vak.heeftVoorraad()) {
        return LeveringFout::VakLeeg;
    }
    if (m_uitgiftevakVol) {
        return LeveringFout::UitgiftevakVol;
    }
    if (m_zetgroepDefect) {
        return LeveringFout::BereidingMislukt;
    }
    if (!heeftBenodigdeIngredienten(m_opties)) {
        return LeveringFout::IngredientOp;
    }
    return LeveringFout::GeenFout;
}

bool KoffieBereiding::heeftBenodigdeIngredienten(const KoffieOpties &opties) const
{
    const int nodigMelk = opties.getMelkNiveau() * melkPerNiveauMl;
    const int nodigSuiker = opties.getSuikerNiveau() * suikerPerNiveauGram;
    return m_waterMl >= basisWaterMl
        && m_bonenGram >= basisBonenGram
        && m_melkMl >= nodigMelk
        && m_suikerGram >= nodigSuiker;
}

void KoffieBereiding::verbruikIngredienten(const KoffieOpties &opties)
{
    m_waterMl -= basisWaterMl;
    m_bonenGram -= basisBonenGram;
    m_melkMl -= opties.getMelkNiveau() * melkPerNiveauMl;
    m_suikerGram -= opties.getSuikerNiveau() * suikerPerNiveauGram;
}

void KoffieBereiding::meldFout(LeveringFout fout)
{
    emit leveringMislukt(fout, leveringFoutNaarTekst(fout));
}
