#ifndef CONFIGURATORPANEL_H
#define CONFIGURATORPANEL_H

#include <QWidget>

#include <functional>
#include <map>

#include "AutomaatListener.h"
#include "Betaalwijze.h"

class AutomaatOntwerp;
class QCheckBox;
class QComboBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QTableWidget;

// UI – de configurator links in het venster: stelt alles in van de automaat
// die rechts getoond wordt (FR6). Naam, leveringssysteem (UC03), kleur,
// aantal rijen en kolommen, betaalwijzen (UC02), melk & suiker (UC07) en de
// inhoud van elk vak: product, prijs, voorraad en capaciteit (UC08, UC09).
//
// Geen business-logica: elke invoer gaat naar het AutomaatOntwerp, dat ze
// controleert. Bij een fout toont het paneel de reden uit het domein.
// Observer: als AutomaatListener blijft het paneel in sync, ook als de
// beheerder iets wijzigt op de achterkant van de automaat.
class ConfiguratorPanel : public QWidget, public AutomaatListener
{
    Q_OBJECT

public:
    explicit ConfiguratorPanel(QWidget *parent = nullptr);
    ~ConfiguratorPanel() override;

    // Welk ontwerp het paneel toont en wijzigt (nullptr = geen). Het ontwerp
    // moet langer leven dan dit paneel, of eerst vervangen worden.
    void setOntwerp(AutomaatOntwerp *ontwerp);

    // AutomaatListener (FR6)
    void automaatGewijzigd() override;

private:
    enum Kolom { KolVak, KolProduct, KolPrijs, KolVoorraad, KolCapaciteit, KolAantal };
    enum class BijFout { Herladen, NietHerladen };

    QGroupBox *maakAlgemeen(QWidget *ouder);
    QGroupBox *maakBetaalwijzen(QWidget *ouder);
    QGroupBox *maakOpties(QWidget *ouder);
    QGroupBox *maakInhoud(QWidget *ouder);
    void voegBetaalwijzeToe(QGroupBox *groep, Betaalwijze betaalwijze, const QString &tekst);

    void laadUitOntwerp();
    void laadVakken();
    void toonKleur();
    void zetCel(int rij, int kolom, const QString &tekst, bool bewerkbaar);

    void kiesKleur();
    void wijzigAfmetingen();
    void celGewijzigd(int rij, int kolom);

    // Voert een wijziging aan het ontwerp uit en toont een eventuele fout.
    void voerUit(const std::function<void()> &wijziging, BijFout bijFout = BijFout::Herladen);
    void toonMelding(const QString &tekst); // leeg = melding verbergen

    AutomaatOntwerp *m_ontwerp = nullptr; // niet-eigenaar

    QLineEdit *m_naam = nullptr;
    QComboBox *m_leveringssysteem = nullptr;
    QPushButton *m_kleur = nullptr;
    QSpinBox *m_rijen = nullptr;
    QSpinBox *m_kolommen = nullptr;
    std::map<Betaalwijze, QCheckBox *> m_betaalwijzen;
    QCheckBox *m_koffieOpties = nullptr;
    QTableWidget *m_inhoud = nullptr;
    QLabel *m_melding = nullptr;
};

#endif // CONFIGURATORPANEL_H
