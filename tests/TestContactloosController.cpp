#include "AutomaatOntwerp.h"
#include "BetalingGeluiden.h"
#include "ContactloosController.h"
#include "MachineView.h"
#include "NepGeluidSpeler.h"
#include "NepTerminal.h"
#include "Voorbeeldontwerpen.h"

#include <QtTest>

// Unit tests voor ContactloosController: de knop "Contactloos" in de UI
// doet een echte contactloze betaling en speelt de geluiden af.
class TestContactloosController : public QObject
{
    Q_OBJECT

private slots:
    void init(); // vóór elke test: verse automaat, terminal en speler
    void cleanup();

    void betalenNaKeuzeSpeeltAkkoordEnSucces();
    void betaaltDePrijsVanHetGekozenVak();
    void zonderKeuzeGeenBetaling();
    void uitverkochtVakWordtNietBetaald();
    void geweigerdeKaartSpeeltNiets();
    void annulerenVergeetDeKeuze();
    void naBetalingMoetOpnieuwGekozenWorden();

private:
    using Namen = std::vector<std::string>;

    QString eersteBeschikbaarVak() const;

    std::unique_ptr<AutomaatOntwerp> m_ontwerp;
    std::unique_ptr<NepTerminal> m_terminal;
    std::unique_ptr<NepGeluidSpeler> m_speler;
    std::unique_ptr<BetalingGeluiden> m_geluiden;
    std::unique_ptr<MachineView> m_view; // bezit de controller (Qt-kind)
};

void TestContactloosController::init()
{
    m_ontwerp = Voorbeeldontwerpen::snoepautomaat();
    m_terminal = std::make_unique<NepTerminal>();
    m_speler = std::make_unique<NepGeluidSpeler>();
    m_geluiden = std::make_unique<BetalingGeluiden>(*m_speler);
    m_view = std::make_unique<MachineView>(*m_ontwerp);
    new ContactloosController(*m_view, *m_terminal, *m_geluiden);
}

void TestContactloosController::cleanup()
{
    m_view.reset(); // eerst de view (en controller), dan wat ze gebruiken
}

QString TestContactloosController::eersteBeschikbaarVak() const
{
    for (const VakOntwerp &vak : m_ontwerp->getVakken()) {
        if (vak.heeftProduct() && !vak.isUitverkocht()) {
            return QString::fromStdString(vak.getCode());
        }
    }
    return {};
}

void TestContactloosController::betalenNaKeuzeSpeeltAkkoordEnSucces()
{
    const QString vak = eersteBeschikbaarVak();
    QVERIFY(!vak.isEmpty());

    emit m_view->vakGekozen(vak);
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Betaling akkoord", "Betaling gelukt"}));
    QCOMPARE(m_terminal->getAantalBevestigingen(), 1);
}

void TestContactloosController::betaaltDePrijsVanHetGekozenVak()
{
    const QString vak = eersteBeschikbaarVak();
    emit m_view->vakGekozen(vak);
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_terminal->getLaatsteBedragCent(), m_ontwerp->getVak(vak.toStdString()).getPrijsCent());
}

void TestContactloosController::zonderKeuzeGeenBetaling()
{
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_terminal->getAantalAutorisaties(), 0);
    QVERIFY(m_speler->getGespeeld().empty());
}

void TestContactloosController::uitverkochtVakWordtNietBetaald()
{
    for (const VakOntwerp &vak : m_ontwerp->getVakken()) {
        if (vak.heeftProduct() && vak.isUitverkocht()) {
            emit m_view->vakGekozen(QString::fromStdString(vak.getCode()));
            emit m_view->contactloosGevraagd();
            QCOMPARE(m_terminal->getAantalAutorisaties(), 0);
            return;
        }
    }
    QSKIP("Het voorbeeldontwerp heeft geen uitverkocht vak");
}

void TestContactloosController::geweigerdeKaartSpeeltNiets()
{
    m_terminal->setAntwoord(TerminalAntwoord::Geweigerd);
    emit m_view->vakGekozen(eersteBeschikbaarVak());
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_terminal->getAantalAutorisaties(), 1);
    QVERIFY(m_speler->getGespeeld().empty());
}

void TestContactloosController::annulerenVergeetDeKeuze()
{
    emit m_view->vakGekozen(eersteBeschikbaarVak());
    emit m_view->annuleerGevraagd();
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_terminal->getAantalAutorisaties(), 0);
}

void TestContactloosController::naBetalingMoetOpnieuwGekozenWorden()
{
    emit m_view->vakGekozen(eersteBeschikbaarVak());
    emit m_view->contactloosGevraagd();
    emit m_view->contactloosGevraagd(); // tweede klik zonder nieuwe keuze

    QCOMPARE(m_terminal->getAantalAutorisaties(), 1);
}

QTEST_MAIN(TestContactloosController)
#include "TestContactloosController.moc"
