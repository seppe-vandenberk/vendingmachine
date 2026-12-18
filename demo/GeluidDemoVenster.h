#ifndef GELUIDDEMOVENSTER_H
#define GELUIDDEMOVENSTER_H

#include "BetalingGeluiden.h"
#include "Briefgeldbetaling.h"
#include "ContactlozeBetaling.h"
#include "Geldbeheer.h"
#include "Muntbetaling.h"
#include "QtGeluidSpeler.h"
#include "SimulatieTerminal.h"

#include <QWidget>

class QLabel;

// Demo – probeer de betaalgeluiden uit met echte betalingen (team A).
// Elke knop doet een betaling via Muntbetaling, Briefgeldbetaling of
// ContactlozeBetaling; BetalingGeluiden luistert mee en speelt de deuntjes.
// Los van de automaat-UI van team B, enkel om te testen en te demonstreren.
class GeluidDemoVenster : public QWidget
{
    Q_OBJECT

public:
    explicit GeluidDemoVenster(QWidget *parent = nullptr);

private:
    static constexpr int muntPrijsCent = 200;
    static constexpr int biljetPrijsCent = 350;
    static constexpr int contactloosPrijsCent = 250;

    void gooiMuntIn();
    void voerBiljetIn();
    void betaalContactloos(TerminalAntwoord antwoord);
    void toonStatus(const QString &tekst);

    // Volgorde telt: de speler moet bestaan vóór de geluiden, en de
    // geluiden vóór de betalingen die ernaar verwijzen.
    QtGeluidSpeler m_speler;
    BetalingGeluiden m_geluiden;
    Geldbeheer m_geldbeheer;
    SimulatieTerminal m_terminal;
    Muntbetaling m_muntbetaling;
    Briefgeldbetaling m_briefgeldbetaling;
    ContactlozeBetaling m_contactlozeBetaling;
    QLabel *m_status = nullptr;
};

#endif // GELUIDDEMOVENSTER_H
