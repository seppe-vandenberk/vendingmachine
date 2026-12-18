#ifndef CONTACTLOOSCONTROLLER_H
#define CONTACTLOOSCONTROLLER_H

#include "ContactlozeBetaling.h"

#include <QObject>
#include <QString>

class BetalingListener;
class MachineView;

// UI – koppelt de knop "Contactloos" van één automaat aan een echte
// ContactlozeBetaling (team A, UC02/UC05/UC06).
//  - onthoudt welk vak de klant gekozen heeft (UC01);
//  - "Contactloos" betaalt de prijs van dat vak via de terminal;
//  - "Annuleer" vergeet de keuze.
// Luisteraars (bv. BetalingGeluiden) horen de betaling via BetalingListener.
//
// Leeft als kind van de MachineView. Terminal en listener moeten langer leven.
class ContactloosController : public QObject
{
    Q_OBJECT

public:
    ContactloosController(MachineView &view, BetaalTerminal &terminal, BetalingListener &listener);

private:
    void kiesVak(const QString &code);
    void betaal();
    void annuleer();

    // Beschikbaar = vak bestaat nog, heeft een product en is niet uitverkocht.
    bool isBeschikbaar(const QString &code) const;
    static QString weigeringsreden(TerminalAntwoord antwoord);

    MachineView &m_view;
    ContactlozeBetaling m_betaling;
    QString m_gekozenVak;
};

#endif // CONTACTLOOSCONTROLLER_H
