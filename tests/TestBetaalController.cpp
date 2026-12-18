#include "AutomaatOntwerp.h"
#include "BetaalController.h"
#include "BetalingGeluiden.h"
#include "MachineView.h"
#include "NepGeluidSpeler.h"
#include "NepTerminal.h"
#include "Voorbeeldontwerpen.h"

#include <QtTest>

// Unit tests voor BetaalController: de betaalzone van de UI (munten, biljetten,
// contactloos, annuleren, geldbeheer) doet echte betalingen met geluid.
class TestBetaalController : public QObject
{
    Q_OBJECT

private slots:
    void init(); // vóór elke test: verse automaat, terminal en speler
    void cleanup();

    // Munten (UC02, UC04, UC06)
    void muntenTotDePrijsSpelenMuntEnSucces();
    void teWeinigMuntenGeeftNogGeenSucces();
    void muntenGaanNaDeBetalingInDeBuisjes();

    // Biljetten (UC02, UC04)
    void biljetSpeeltBiljetEnSuccesEnGaatNaarKassa();

    // Contactloos (UC02, UC06)
    void contactloosSpeeltAkkoordEnSucces();
    void contactloosBetaaltDePrijsVanHetVak();
    void geweigerdeKaartSpeeltNiets();

    // Keuze & annuleren (UC01, UC05)
    void zonderKeuzeWordtGeldTeruggegeven();
    void uitverkochtVakWordtNietBetaald();
    void annulerenGeeftGeldTerugZonderSucces();
    void naBetalingMoetOpnieuwGekozenWorden();
    void eenBetaalwijzePerAankoop();

    // Geldbeheer (UC10)
    void buisjesAanvullenVultTotCapaciteit();
    void kassaLegenMaaktKassaLeeg();

private:
    using Namen = std::vector<std::string>;

    QString vakMetPrijsTussen(int minCent, int maxCent) const;
    int prijs(const QString &vak) const;

    std::unique_ptr<AutomaatOntwerp> m_ontwerp;
    std::unique_ptr<NepTerminal> m_terminal;
    std::unique_ptr<NepGeluidSpeler> m_speler;
    std::unique_ptr<BetalingGeluiden> m_geluiden;
    std::unique_ptr<MachineView> m_view;   // bezit de controller (Qt-kind)
    BetaalController *m_controller = nullptr;
};

void TestBetaalController::init()
{
    m_ontwerp = Voorbeeldontwerpen::snoepautomaat();
    m_terminal = std::make_unique<NepTerminal>();
    m_speler = std::make_unique<NepGeluidSpeler>();
    m_geluiden = std::make_unique<BetalingGeluiden>(*m_speler);
    m_view = std::make_unique<MachineView>(*m_ontwerp);
    m_controller = new BetaalController(*m_view, *m_terminal, *m_geluiden);
}

void TestBetaalController::cleanup()
{
    m_view.reset(); // eerst de view (en controller), dan wat ze gebruiken
}

QString TestBetaalController::vakMetPrijsTussen(int minCent, int maxCent) const
{
    for (const VakOntwerp &vak : m_ontwerp->getVakken()) {
        if (vak.heeftProduct() && !vak.isUitverkocht()
            && vak.getPrijsCent() >= minCent && vak.getPrijsCent() <= maxCent) {
            return QString::fromStdString(vak.getCode());
        }
    }
    return {};
}

int TestBetaalController::prijs(const QString &vak) const
{
    return m_ontwerp->getVak(vak.toStdString()).getPrijsCent();
}

void TestBetaalController::muntenTotDePrijsSpelenMuntEnSucces()
{
    const QString vak = vakMetPrijsTussen(5, 10000);
    QVERIFY(!vak.isEmpty());
    emit m_view->vakGekozen(vak);

    const int aantalMunten = prijs(vak) / 5;
    for (int i = 0; i < aantalMunten; ++i) {
        emit m_view->muntIngeworpen(5); // gepast betalen met 5 cent
    }

    Namen verwacht(static_cast<std::size_t>(aantalMunten), "Munt ingeworpen");
    verwacht.push_back("Betaling gelukt");
    QCOMPARE(m_speler->getGespeeld(), verwacht);
}

void TestBetaalController::teWeinigMuntenGeeftNogGeenSucces()
{
    const QString vak = vakMetPrijsTussen(105, 10000);
    if (vak.isEmpty())
        QSKIP("Geen vak duurder dan € 1");
    emit m_view->vakGekozen(vak);
    emit m_view->muntIngeworpen(100);

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Munt ingeworpen"}));
}

void TestBetaalController::muntenGaanNaDeBetalingInDeBuisjes()
{
    const QString vak = vakMetPrijsTussen(5, 200);
    if (vak.isEmpty())
        QSKIP("Geen vak van hoogstens € 2");
    const int voor = m_controller->getGeldbeheer().getAantalInBuisje(Munt::Euro2);

    emit m_view->vakGekozen(vak);
    emit m_view->muntIngeworpen(200);

    QCOMPARE(m_controller->getGeldbeheer().getAantalInBuisje(Munt::Euro2), voor + 1);
    QCOMPARE(m_speler->getGespeeld().back(), std::string("Betaling gelukt"));
}

void TestBetaalController::biljetSpeeltBiljetEnSuccesEnGaatNaarKassa()
{
    const QString vak = vakMetPrijsTussen(5, 500);
    if (vak.isEmpty())
        QSKIP("Geen vak van hoogstens € 5");
    emit m_view->vakGekozen(vak);
    emit m_view->biljetIngevoerd(500);

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Biljet opgeslorpt", "Betaling gelukt"}));
    QCOMPARE(m_controller->getGeldbeheer().getKassaTotaalCent(), 500);
}

void TestBetaalController::contactloosSpeeltAkkoordEnSucces()
{
    emit m_view->vakGekozen(vakMetPrijsTussen(5, 10000));
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Betaling akkoord", "Betaling gelukt"}));
    QCOMPARE(m_terminal->getAantalBevestigingen(), 1);
}

void TestBetaalController::contactloosBetaaltDePrijsVanHetVak()
{
    const QString vak = vakMetPrijsTussen(5, 10000);
    emit m_view->vakGekozen(vak);
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_terminal->getLaatsteBedragCent(), prijs(vak));
}

void TestBetaalController::geweigerdeKaartSpeeltNiets()
{
    m_terminal->setAntwoord(TerminalAntwoord::Geweigerd);
    emit m_view->vakGekozen(vakMetPrijsTussen(5, 10000));
    emit m_view->contactloosGevraagd();

    QCOMPARE(m_terminal->getAantalAutorisaties(), 1);
    QVERIFY(m_speler->getGespeeld().empty());
}

void TestBetaalController::zonderKeuzeWordtGeldTeruggegeven()
{
    const int buisje = m_controller->getGeldbeheer().getAantalInBuisje(Munt::Euro1);

    emit m_view->muntIngeworpen(100);
    emit m_view->biljetIngevoerd(500);
    emit m_view->contactloosGevraagd();

    QVERIFY(m_speler->getGespeeld().empty());
    QCOMPARE(m_terminal->getAantalAutorisaties(), 0);
    QCOMPARE(m_controller->getGeldbeheer().getAantalInBuisje(Munt::Euro1), buisje);
    QCOMPARE(m_controller->getGeldbeheer().getKassaTotaalCent(), 0);
}

void TestBetaalController::uitverkochtVakWordtNietBetaald()
{
    for (const VakOntwerp &vak : m_ontwerp->getVakken()) {
        if (vak.heeftProduct() && vak.isUitverkocht()) {
            emit m_view->vakGekozen(QString::fromStdString(vak.getCode()));
            emit m_view->muntIngeworpen(200);
            emit m_view->contactloosGevraagd();
            QVERIFY(m_speler->getGespeeld().empty());
            return;
        }
    }
    QSKIP("Het voorbeeldontwerp heeft geen uitverkocht vak");
}

void TestBetaalController::annulerenGeeftGeldTerugZonderSucces()
{
    const QString vak = vakMetPrijsTussen(105, 10000);
    if (vak.isEmpty())
        QSKIP("Geen vak duurder dan € 1");
    const int buisje = m_controller->getGeldbeheer().getAantalInBuisje(Munt::Euro1);

    emit m_view->vakGekozen(vak);
    emit m_view->muntIngeworpen(100);
    emit m_view->annuleerGevraagd();

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Munt ingeworpen"})); // geen succes
    QCOMPARE(m_controller->getGeldbeheer().getAantalInBuisje(Munt::Euro1), buisje); // niets gestort

    emit m_view->muntIngeworpen(100); // keuze is vergeten → teruggegeven
    QCOMPARE(m_speler->getGespeeld().size(), std::size_t{1});
}

void TestBetaalController::naBetalingMoetOpnieuwGekozenWorden()
{
    emit m_view->vakGekozen(vakMetPrijsTussen(5, 10000));
    emit m_view->contactloosGevraagd();
    emit m_view->contactloosGevraagd(); // tweede klik zonder nieuwe keuze

    QCOMPARE(m_terminal->getAantalAutorisaties(), 1);
}

void TestBetaalController::eenBetaalwijzePerAankoop()
{
    const QString vak = vakMetPrijsTussen(105, 10000);
    if (vak.isEmpty())
        QSKIP("Geen vak duurder dan € 1");
    emit m_view->vakGekozen(vak);
    emit m_view->muntIngeworpen(100);

    emit m_view->biljetIngevoerd(500);  // geweigerd
    emit m_view->contactloosGevraagd(); // geweigerd

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Munt ingeworpen"}));
    QCOMPARE(m_terminal->getAantalAutorisaties(), 0);
    QCOMPARE(m_controller->getGeldbeheer().getKassaTotaalCent(), 0);
}

void TestBetaalController::buisjesAanvullenVultTotCapaciteit()
{
    emit m_view->buisjesAanvullenGevraagd();

    const Geldbeheer &geld = m_controller->getGeldbeheer();
    for (Munt munt : alleMunten) {
        QCOMPARE(geld.getAantalInBuisje(munt), geld.getCapaciteitPerBuisje());
    }
}

void TestBetaalController::kassaLegenMaaktKassaLeeg()
{
    const QString vak = vakMetPrijsTussen(5, 500);
    if (vak.isEmpty())
        QSKIP("Geen vak van hoogstens € 5");
    emit m_view->vakGekozen(vak);
    emit m_view->biljetIngevoerd(500);
    QCOMPARE(m_controller->getGeldbeheer().getKassaTotaalCent(), 500);

    emit m_view->kassaLegenGevraagd();
    QCOMPARE(m_controller->getGeldbeheer().getKassaTotaalCent(), 0);
}

QTEST_MAIN(TestBetaalController)
#include "TestBetaalController.moc"
