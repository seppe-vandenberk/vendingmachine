#ifndef MACHINEVOORKANT_H
#define MACHINEVOORKANT_H

#include <QFrame>
#include <QHash>
#include <QString>

class AutomaatOntwerp;
class Keypad;
class QHBoxLayout;
class QGridLayout;
class QLabel;
class VakKnop;

// UI – de voorkant van een automaat, zoals de klant ze ziet (UC01–UC07):
// vitrine met vakken, display, keypad, betaalzone, wisselgeldbakje en uitgiftevak.
//
// Toont het AutomaatOntwerp; klantacties gaan als signal naar buiten (te
// koppelen aan de Automaat van Team B). De structuur (aantal vakken,
// betaalwijzen, koffie-opties) ligt vast bij constructie: verandert ze, dan
// maakt MachineView een nieuwe voorkant. werkBij() toont de rest opnieuw.
class MachineVoorkant : public QFrame
{
    Q_OBJECT

public:
    explicit MachineVoorkant(const AutomaatOntwerp &ontwerp, QWidget *parent = nullptr);

    void werkBij(); // naam, producten, prijzen en voorraad opnieuw tonen
    void toonMelding(const QString &tekst);
    void toonInUitgiftevak(const QString &tekst); // leeg = niets in het vak

signals:
    void vakGekozen(const QString &code);             // UC01
    void supplementenGewijzigd(int melk, int suiker); // UC07
    void contactloosGevraagd();                       // UC02
    void annuleerGevraagd();                          // UC05
    void productUitgenomen();                         // UC03

private:
    // Niveaus zoals in KoffieOpties (Team C): melk 0–2, suiker 0–3.
    static constexpr int kMaxMelk = 2;
    static constexpr int kMaxSuiker = 3;

    QWidget *maakVitrine();
    QWidget *maakBedieningspaneel();
    QGridLayout *maakKoffieOpties(QWidget *ouder);
    QWidget *maakBetaalzone(QWidget *ouder);
    QLabel *maakGleuf(const QString &tekst, QWidget *ouder) const;
    QHBoxLayout *maakUitgiftezone();

    void kiesVak(const QString &code);
    void codeIngevoerd(const QString &code);

    const AutomaatOntwerp &m_ontwerp;
    QHash<QString, VakKnop *> m_vakKnoppen; // vakcode → knop
    QLabel *m_titel = nullptr;
    QLabel *m_display = nullptr;
    QLabel *m_uitgifte = nullptr;
    Keypad *m_keypad = nullptr;
};

#endif // MACHINEVOORKANT_H
