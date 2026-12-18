#include "BasisUitgifte.h"

#include "Uitgiftevak.h"
#include "Vak.h"

#include <algorithm>

bool BasisUitgifte::kanLeveren(const Vak &vak) const
{
    return controleerLevering(vak) == LeveringFout::GeenFout;
}

bool BasisUitgifte::lever(Vak &vak)
{
    const LeveringFout fout = controleerLevering(vak);
    if (fout != LeveringFout::GeenFout) {
        meldMislukt(fout);
        return false;
    }

    const std::string product = haalProductOp(vak);
    if (product.empty()) {
        meldMislukt(LeveringFout::VakLeeg);
        return false;
    }

    if (m_uitgiftevak != nullptr && !m_uitgiftevak->plaatsProduct(vak.getCode(), product)) {
        meldMislukt(LeveringFout::UitgiftevakVol);
        return false;
    }

    m_laatstGeleverdProduct = product;
    m_laatsteFout = LeveringFout::GeenFout;
    meldGeleverd(vak.getCode(), product);
    return true;
}

LeveringFout BasisUitgifte::getLaatsteFout() const
{
    return m_laatsteFout;
}

std::string BasisUitgifte::getLaatsteFoutOmschrijving() const
{
    return foutOmschrijving(m_laatsteFout);
}

const std::string &BasisUitgifte::getLaatstGeleverdProduct() const
{
    return m_laatstGeleverdProduct;
}

bool BasisUitgifte::isUitgiftevakVol() const
{
    return m_uitgiftevakVol || (m_uitgiftevak != nullptr && m_uitgiftevak->bevatProduct());
}

void BasisUitgifte::setUitgiftevakVol(bool vol)
{
    m_uitgiftevakVol = vol;
}

void BasisUitgifte::koppelUitgiftevak(Uitgiftevak *uitgiftevak)
{
    m_uitgiftevak = uitgiftevak;
}

void BasisUitgifte::setListener(LeveringListener *listener)
{
    m_listeners.clear();
    if (listener != nullptr) {
        m_listeners.push_back(listener);
    }
}

void BasisUitgifte::voegListenerToe(LeveringListener &listener)
{
    if (std::find(m_listeners.begin(), m_listeners.end(), &listener) == m_listeners.end()) {
        m_listeners.push_back(&listener);
    }
}

void BasisUitgifte::verwijderListener(LeveringListener &listener)
{
    m_listeners.erase(std::remove(m_listeners.begin(), m_listeners.end(), &listener),
                      m_listeners.end());
}

std::string BasisUitgifte::foutOmschrijving(LeveringFout fout)
{
    switch (fout) {
    case LeveringFout::GeenFout:
        return "Geen fout";
    case LeveringFout::VakLeeg:
        return "Vak is leeg";
    case LeveringFout::UitgiftevakVol:
        return "Uitgiftevak bevat nog een niet-opgehaald product";
    case LeveringFout::SpiraalGeblokkeerd:
        return "Spiraal is geblokkeerd";
    case LeveringFout::LiftGeblokkeerd:
        return "Liftmechanisme is geblokkeerd";
    case LeveringFout::KoelingDefect:
        return "Koeling van drankautomaat is defect of buiten temperatuurbereik";
    case LeveringFout::IngredientOp:
        return "Onvoldoende ingredienten voor koffiebereiding";
    case LeveringFout::BereidingMislukt:
        return "Koffiezetgroep is defect of bereiding mislukt";
    }
    return "Onbekende leveringsfout";
}

std::string BasisUitgifte::haalProductOp(Vak &vak)
{
    return vak.neemVolgendProduct();
}

LeveringFout BasisUitgifte::controleerBasisVoorwaarden(const Vak &vak) const
{
    if (isUitgiftevakVol()) {
        return LeveringFout::UitgiftevakVol;
    }
    if (!vak.heeftVoorraad()) {
        return LeveringFout::VakLeeg;
    }
    return LeveringFout::GeenFout;
}

void BasisUitgifte::meldMislukt(LeveringFout fout)
{
    m_laatsteFout = fout;
    const std::string omschrijving = foutOmschrijving(fout);
    const std::vector<LeveringListener *> listeners = m_listeners;
    for (LeveringListener *listener : listeners) {
        if (std::find(m_listeners.begin(), m_listeners.end(), listener) != m_listeners.end()) {
            listener->onLeveringMislukt(fout, omschrijving);
        }
    }
}

void BasisUitgifte::meldGeleverd(const std::string &vakCode, const std::string &productNaam)
{
    const std::vector<LeveringListener *> listeners = m_listeners;
    for (LeveringListener *listener : listeners) {
        if (std::find(m_listeners.begin(), m_listeners.end(), listener) != m_listeners.end()) {
            listener->onProductGeleverd(vakCode, productNaam);
        }
    }
}
