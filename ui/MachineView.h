#ifndef MACHINEVIEW_H
#define MACHINEVIEW_H

#include <QString>
#include <QWidget>

#include <cstdint>

#include "AutomaatListener.h"

class AutomaatOntwerp;
class Geldbeheer;
class MachineAchterkant;
class MachineVoorkant;
class QStackedWidget;
class QToolButton;

// UI – één automaat, centraal in beeld, met een pijl aan de zijkant om hem
// om te draaien: voorkant (klant) ↔ achterkant (beheerder).
//
// Observer: luistert als AutomaatListener naar het AutomaatOntwerp (FR6).
// Na elke wijziging tekenen beide kanten opnieuw; verandert de structuur
// (vakken, betaalwijzen, koffie-opties), dan komt er een nieuwe voorkant.
// De signals van beide kanten worden doorgegeven, zodat wie koppelt niet
// hoeft te weten welke voorkant er op dat moment getoond wordt.
class MachineView : public QWidget, public AutomaatListener
{
    Q_OBJECT

public:
    // Het ontwerp moet langer leven dan deze view.
    explicit MachineView(AutomaatOntwerp &ontwerp, QWidget *parent = nullptr);
    ~MachineView() override;

    AutomaatOntwerp &getOntwerp() const;

    // Doorgegeven aan de voorkant / achterkant.
    void toonMelding(const QString &tekst);
    void toonInUitgiftevak(const QString &tekst);
    void toonLevering(const QString &vakCode); // UC03: product in het vak animeren
    void toonGeldbeheer(const Geldbeheer &geldbeheer);
    void voegLogToe(const QString &regel);

    // AutomaatListener (FR6)
    void automaatGewijzigd() override;

public slots:
    void toonVoorkant();
    void toonAchterkant();

signals:
    void ontwerpGewijzigd();

    // Voorkant (klant)
    void vakGekozen(const QString &code);             // UC01
    void supplementenGewijzigd(int melk, int suiker); // UC07
    void muntIngeworpen(int bedragCent);              // UC02
    void biljetIngevoerd(int bedragCent);             // UC02
    void contactloosGevraagd();                       // UC02
    void annuleerGevraagd();                          // UC05
    void productUitgenomen();                         // UC03

    // Achterkant (beheerder)
    void buisjesAanvullenGevraagd(); // UC10
    void kassaLegenGevraagd();       // UC10
    void logHerladenGevraagd();      // UC11

private:
    void maakNieuweVoorkant();
    QString structuur() const;
    QToolButton *maakPijl(const QString &symbool, const QString &uitleg);
    void pasStijlToe();

    AutomaatOntwerp &m_ontwerp;
    QStackedWidget *m_stapel = nullptr;
    MachineVoorkant *m_voorkant = nullptr;
    MachineAchterkant *m_achterkant = nullptr;
    QToolButton *m_pijlNaarAchter = nullptr;
    QToolButton *m_pijlNaarVoor = nullptr;
    QString m_structuur;        // structuur waarmee de huidige voorkant gebouwd is
    std::uint32_t m_kleur = 0;  // kleur waarmee de stijl berekend is
};

#endif // MACHINEVIEW_H
