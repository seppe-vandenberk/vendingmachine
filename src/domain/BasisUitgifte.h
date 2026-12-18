#ifndef BASISUITGIFTE_H
#define BASISUITGIFTE_H

#include "LeveringFout.h"
#include "LeveringListener.h"
#include "Productuitgifte.h"

#include <string>
#include <vector>

class Uitgiftevak;

// Team C – abstracte basisklasse voor alle Productuitgifte-strategieen
// (Strategy + Template Method + Observer).
// UC03 product ontvangen · FR1 leverbaarheid · FR3 foutmelding voor FoutcodeBeheer.
//
// Foutprioriteit in controleerLevering():
//  1. Hardwarespecifieke fouten (subklasse: bv. SpiraalGeblokkeerd, KoelingDefect)
//  2. UitgiftevakVol
//  3. VakLeeg
class BasisUitgifte : public Productuitgifte
{
public:
    ~BasisUitgifte() override = default;

    // Productuitgifte
    bool kanLeveren(const Vak &vak) const override;
    bool lever(Vak &vak) override;

    LeveringFout getLaatsteFout() const;
    std::string getLaatsteFoutOmschrijving() const;
    const std::string &getLaatstGeleverdProduct() const;

    bool isUitgiftevakVol() const;
    void setUitgiftevakVol(bool vol);

    // Optionele koppeling met het domein-Uitgiftevak (niet-eigenaar):
    // bij succesvolle levering wordt het product erin geplaatst en
    // isUitgiftevakVol() leest rechtstreeks uit het vak.
    void koppelUitgiftevak(Uitgiftevak *uitgiftevak);

    // Observer-beheer (niet-eigenaar)
    void setListener(LeveringListener *listener);
    void voegListenerToe(LeveringListener &listener);
    void verwijderListener(LeveringListener &listener);

    static std::string foutOmschrijving(LeveringFout fout);

protected:
    virtual LeveringFout controleerLevering(const Vak &vak) const = 0;
    virtual std::string haalProductOp(Vak &vak);

    LeveringFout controleerBasisVoorwaarden(const Vak &vak) const;

private:
    void meldMislukt(LeveringFout fout);
    void meldGeleverd(const std::string &vakCode, const std::string &productNaam);

    bool m_uitgiftevakVol = false;
    Uitgiftevak *m_uitgiftevak = nullptr; // geen eigendom
    LeveringFout m_laatsteFout = LeveringFout::GeenFout;
    std::string m_laatstGeleverdProduct;
    std::vector<LeveringListener *> m_listeners; // geen eigendom
};

#endif // BASISUITGIFTE_H
