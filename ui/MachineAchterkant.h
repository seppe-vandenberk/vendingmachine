#ifndef MACHINEACHTERKANT_H
#define MACHINEACHTERKANT_H

#include <QFrame>
#include <QString>

class AutomaatOntwerp;
class Geldbeheer;
class QLabel;
class QListWidget;
class QTableWidget;

// UI – de achterkant van een automaat, voor de beheerder (UC08–UC11):
// voorraad & prijzen, geldbeheer en foutcodes.
//
// Prijswijzigingen en bijvullen vraagt ze aan het AutomaatOntwerp; dat
// controleert de invoer en verwittigt daarna alle listeners. Geldbeheer en
// logboek toont ze enkel; de knoppen daarvoor gaan als signal naar buiten.
class MachineAchterkant : public QFrame
{
    Q_OBJECT

public:
    explicit MachineAchterkant(AutomaatOntwerp &ontwerp, QWidget *parent = nullptr);

    void werkBij(); // naam en vakken opnieuw tonen
    void toonGeldbeheer(const Geldbeheer &geldbeheer); // UC10
    void voegLogToe(const QString &regel);             // UC11

signals:
    void buisjesAanvullenGevraagd(); // UC10
    void kassaLegenGevraagd();       // UC10
    void logHerladenGevraagd();      // UC11

private:
    enum Kolom { KolVak, KolProduct, KolVoorraad, KolCapaciteit, KolPrijs, KolAantal };

    QWidget *maakVoorraadPagina(QWidget *ouder);
    QWidget *maakGeldPagina(QWidget *ouder);
    QWidget *maakLogPagina(QWidget *ouder);

    void zetCel(int rij, int kolom, const QString &tekst, bool bewerkbaar);
    void prijsGewijzigd(int rij, int kolom);
    void vulGeselecteerdVakAan();
    void toonMelding(const QString &tekst); // leeg = melding verbergen

    AutomaatOntwerp &m_ontwerp;
    QLabel *m_titel = nullptr;
    QTableWidget *m_voorraad = nullptr;
    QLabel *m_melding = nullptr;
    QTableWidget *m_geld = nullptr;
    QLabel *m_kassa = nullptr;
    QListWidget *m_log = nullptr;
};

#endif // MACHINEACHTERKANT_H
