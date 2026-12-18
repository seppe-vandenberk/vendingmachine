#ifndef MACHINEVIEW_H
#define MACHINEVIEW_H

#include <QColor>
#include <QMap>
#include <QString>
#include <QWidget>

#include "AutomaatListener.h"

class QLabel;
class QListWidget;
class QStackedWidget;
class QTableWidget;
class QToolButton;

// Instellingen die één automaattype onderscheidt van een ander.
// Hetzelfde template wordt gebruikt voor snoep-, drank- en koffieautomaat.
struct MachineConfig
{
    QString naam;              // bv. "Snoepautomaat"
    QColor kleur;              // hoofdkleur van de behuizing
    int rijen = 4;             // vakken: rijen A, B, C, ...
    int kolommen = 4;          // vakken: kolommen 1, 2, 3, ...
    bool supplementen = false; // koffie: melk & suiker (UC07)
};

// Visueel template van een automaat.
//  - Voorkant (klant): vitrine met vakken, display, keypad, betaalzone, uitgiftevak.
//  - Achterkant (beheer): voorraad & prijzen, geldbeheer, foutcodes.
// De pijl aan de zijkant draait de automaat om.
//
// De view bevat geen domeinlogica: ze toont wat het domein haar geeft
// (setVak, setBuisje, ...) en meldt acties van de gebruiker via signals.
class MachineView : public QWidget, public AutomaatListener
{
    Q_OBJECT

public:
    explicit MachineView(const MachineConfig &config, QWidget *parent = nullptr);

    // --- Gegevens tonen (aangeroepen vanuit het domein) ---
    void setVak(const QString &code, const QString &product, int prijsCent,
                int voorraad, int capaciteit);
    void setDisplay(const QString &tekst);
    void setUitgifte(const QString &tekst);
    void setBuisje(int coupureCent, int aantal);
    void setKassa(int totaalCent);
    void voegLogToe(const QString &regel);

    // AutomaatListener (FR6): domein is gewijzigd -> opnieuw tekenen.
    void automaatGewijzigd() override;

public slots:
    void toonVoorkant();
    void toonAchterkant();

signals:
    // Voorkant (klant)
    void vakGekozen(const QString &code);                    // UC01
    void supplementenGewijzigd(int melk, int suiker);        // UC07
    void contactloosGevraagd();                              // UC02
    void annuleerGevraagd();                                 // UC05
    void productUitgenomen();                                // UC03

    // Achterkant (beheer)
    void bijvullenGevraagd(const QString &code);             // UC08
    void prijsGewijzigd(const QString &code, int prijsCent); // UC09
    void buisjesAanvullenGevraagd();                         // UC10
    void kassaLegenGevraagd();                               // UC10
    void logHerladenGevraagd();                              // UC11

private:
    struct VakInfo
    {
        QString product;
        int prijsCent = 0;
        int voorraad = 0;
        int capaciteit = 0;
        QToolButton *knop = nullptr;
        int tabelRij = -1;
    };

    QWidget *maakVoorkant();
    QWidget *maakAchterkant();
    QToolButton *maakPijl(const QString &symbool, const QString &tip);
    void pasStijlToe();

    void drukToets(const QString &toets);
    void kiesVak(const QString &code);
    void werkVakBij(const QString &code);
    void prijsCelGewijzigd(int rij, int kolom);

    MachineConfig m_config;
    QMap<QString, VakInfo> m_vakken;
    QString m_invoer;

    QStackedWidget *m_stack = nullptr;
    QToolButton *m_pijlAchter = nullptr;
    QToolButton *m_pijlTerug = nullptr;
    QLabel *m_display = nullptr;
    QLabel *m_uitgifte = nullptr;
    QTableWidget *m_voorraadTabel = nullptr;
    QTableWidget *m_geldTabel = nullptr;
    QLabel *m_kassaLabel = nullptr;
    QListWidget *m_log = nullptr;
};

#endif // MACHINEVIEW_H
