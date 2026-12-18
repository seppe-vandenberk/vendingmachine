#ifndef BETAALCONTROLLER_H
#define BETAALCONTROLLER_H

#include "Briefgeldbetaling.h"
#include "ContactlozeBetaling.h"
#include "Geldbeheer.h"
#include "Muntbetaling.h"

#include <QObject>
#include <QString>

#include <vector>

class BetalingListener;
class MachineView;

// UI – koppelt de betaalzone van één automaat aan de betaalsystemen van
// team A (UC02, UC04, UC05, UC06, UC10):
//  - onthoudt het product dat de klant met de code koos (UC01);
//  - munten en biljetten gaan naar Muntbetaling / Briefgeldbetaling, de knop
//    "Contactloos" naar ContactlozeBetaling (Strategy);
//  - bij voldaan wordt de betaling afgerond en het wisselgeld getoond (UC04);
//  - "Annuleer" geeft het ingeworpen geld terug (UC05);
//  - de achterkant toont het geld en kan buisjes aanvullen en de kassa legen (UC10).
// Luisteraars (bv. BetalingGeluiden) horen elke betaling via BetalingListener.
//
// Eén betaalwijze per aankoop: wie met munten begon, kan niet met een biljet
// verder (het biljet wordt teruggegeven).
// Leeft als kind van de MachineView. Terminal en listener moeten langer leven.
class BetaalController : public QObject
{
    Q_OBJECT

public:
    BetaalController(MachineView &view, BetaalTerminal &terminal, BetalingListener &listener);

    const Geldbeheer &getGeldbeheer() const;

private:
    static constexpr int kStartaantalPerBuisje = 20;

    // Reacties op de view
    void kiesVak(const QString &code);
    void werpMuntIn(int bedragCent);
    void voerBiljetIn(int bedragCent);
    void betaalContactloos();
    void annuleer();
    void vulBuisjesAan();
    void legeKassa();

    // Gedeelde stappen
    void ontvangCash(ContanteBetaling &betaling, int bedragCent, const QString &soort);
    void rondAf(AbstracteBetaling &betaling, const QString &betaalwijze);
    const AbstracteBetaling *betalingMetGeld() const; // nullptr = er is nog niets betaald
    bool isBeschikbaar(const QString &code) const;
    int prijsVanKeuze() const;
    QString keuzeTekst() const; // "A1  Mars"
    void toonGeld();

    static int som(const std::vector<int> &coupures);
    static QString reden(BetalingControle controle);

    MachineView &m_view;
    Geldbeheer m_geldbeheer;
    Muntbetaling m_muntbetaling;
    Briefgeldbetaling m_briefgeldbetaling;
    ContactlozeBetaling m_contactlozeBetaling;
    QString m_gekozenVak;
};

#endif // BETAALCONTROLLER_H
