#include "Productuitgifte.h"
#include "SpiraalUitgifte.h"
#include "TelLeveringListener.h"
#include "Uitgiftevak.h"
#include "Vak.h"

#include <QtTest>

#include <memory>
#include <stdexcept>

Q_DECLARE_METATYPE(LeveringFout)

// Unit tests voor SpiraalUitgifte en BasisUitgifte (UC03, UC08, FR1, FR3, UC11).
class TestSpiraalUitgifte : public QObject
{
    Q_OBJECT

private slots:
    void init();

    // UC03 / UC08 – FIFO-levering via Productuitgifte
    void spiraalLevertFifoViaInterface();
    void vakWeigertLegeProductnaam();

    // FR1 / FR3 – foutgevallen en voorraadbehoud
    void leegVakWordtGeweigerd();
    void geblokkeerdeSpiraalHoudtVoorraadIntact();
    void volUitgiftevakBlokkeertLevering();
    void gekoppeldUitgiftevakBlokkeertTotUitnemen();

    // UC11 / Observer – foutomschrijvingen en listeners
    void foutOmschrijvingVoorAlleFoutcodes_data();
    void foutOmschrijvingVoorAlleFoutcodes();
    void listenersOntvangenSuccesEnFoutEvents();

private:
    std::unique_ptr<SpiraalUitgifte> m_spiraal;
    std::unique_ptr<TelLeveringListener> m_listener;
};

void TestSpiraalUitgifte::init()
{
    m_spiraal = std::make_unique<SpiraalUitgifte>();
    m_listener = std::make_unique<TelLeveringListener>();
    m_spiraal->setListener(m_listener.get());
}

void TestSpiraalUitgifte::spiraalLevertFifoViaInterface()
{
    Productuitgifte &uitgifte = *m_spiraal;
    Vak vak("A1", "Snickers");
    vak.voegProductToe("Snickers #1");
    vak.voegProductToe("Snickers #2");

    QVERIFY(uitgifte.kanLeveren(vak));
    QVERIFY(uitgifte.lever(vak));
    QCOMPARE(m_spiraal->getLaatsteFout(), LeveringFout::GeenFout);
    QCOMPARE(m_spiraal->getLaatstGeleverdProduct(), std::string("Snickers #1"));
    QCOMPARE(vak.voorraadAantal(), 1);

    QVERIFY(uitgifte.lever(vak));
    QCOMPARE(m_spiraal->getLaatstGeleverdProduct(), std::string("Snickers #2"));
    QCOMPARE(vak.voorraadAantal(), 0);
}

void TestSpiraalUitgifte::vakWeigertLegeProductnaam()
{
    Vak vak("F1", "Test");
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, vak.voegProductToe(""));
}

void TestSpiraalUitgifte::leegVakWordtGeweigerd()
{
    Vak leegVak("A2", "Twix");
    QVERIFY(!m_spiraal->kanLeveren(leegVak));
    QVERIFY(!m_spiraal->lever(leegVak));
    QCOMPARE(m_spiraal->getLaatsteFout(), LeveringFout::VakLeeg);
}

void TestSpiraalUitgifte::geblokkeerdeSpiraalHoudtVoorraadIntact()
{
    Vak vak("A3", "Mars");
    vak.voegProductToe("Mars #1");

    m_spiraal->setSpiraalGeblokkeerd(true);
    QVERIFY(m_spiraal->isSpiraalGeblokkeerd());
    QVERIFY(!m_spiraal->kanLeveren(vak));
    QVERIFY(!m_spiraal->lever(vak));
    QCOMPARE(m_spiraal->getLaatsteFout(), LeveringFout::SpiraalGeblokkeerd);
    QCOMPARE(vak.voorraadAantal(), 1);

    m_spiraal->setSpiraalGeblokkeerd(false);
    QVERIFY(!m_spiraal->isSpiraalGeblokkeerd());
    QVERIFY(m_spiraal->lever(vak));
    QCOMPARE(vak.voorraadAantal(), 0);
}

void TestSpiraalUitgifte::volUitgiftevakBlokkeertLevering()
{
    Vak vak("B1", "Chips");
    vak.voegProductToe("Chips #1");

    m_spiraal->setUitgiftevakVol(true);
    QVERIFY(m_spiraal->isUitgiftevakVol());
    QVERIFY(!m_spiraal->kanLeveren(vak));
    QVERIFY(!m_spiraal->lever(vak));
    QCOMPARE(m_spiraal->getLaatsteFout(), LeveringFout::UitgiftevakVol);
    QCOMPARE(vak.voorraadAantal(), 1);

    m_spiraal->setUitgiftevakVol(false);
    QVERIFY(m_spiraal->lever(vak));
    QCOMPARE(vak.voorraadAantal(), 0);
}

void TestSpiraalUitgifte::gekoppeldUitgiftevakBlokkeertTotUitnemen()
{
    Uitgiftevak uitgiftevak;
    m_spiraal->koppelUitgiftevak(&uitgiftevak);

    Vak vak("B2", "Leo");
    vak.voegProductToe("Leo #1");
    vak.voegProductToe("Leo #2");

    QVERIFY(m_spiraal->lever(vak));
    QVERIFY(uitgiftevak.bevatProduct());
    QCOMPARE(uitgiftevak.getProductNaam(), std::string("Leo #1"));
    QVERIFY(!m_spiraal->kanLeveren(vak));
    QVERIFY(!m_spiraal->lever(vak));
    QCOMPARE(m_spiraal->getLaatsteFout(), LeveringFout::UitgiftevakVol);
    QCOMPARE(vak.voorraadAantal(), 1);

    QCOMPARE(uitgiftevak.neemUit(), std::string("Leo #1"));
    QVERIFY(m_spiraal->kanLeveren(vak));
    QVERIFY(m_spiraal->lever(vak));
    QCOMPARE(uitgiftevak.getProductNaam(), std::string("Leo #2"));
}

void TestSpiraalUitgifte::foutOmschrijvingVoorAlleFoutcodes_data()
{
    QTest::addColumn<LeveringFout>("fout");
    QTest::addColumn<QString>("verwacht");
    QTest::newRow("GeenFout") << LeveringFout::GeenFout << QStringLiteral("Geen fout");
    QTest::newRow("VakLeeg") << LeveringFout::VakLeeg << QStringLiteral("Vak is leeg");
    QTest::newRow("UitgiftevakVol")
        << LeveringFout::UitgiftevakVol
        << QStringLiteral("Uitgiftevak bevat nog een niet-opgehaald product");
    QTest::newRow("SpiraalGeblokkeerd")
        << LeveringFout::SpiraalGeblokkeerd << QStringLiteral("Spiraal is geblokkeerd");
    QTest::newRow("LiftGeblokkeerd")
        << LeveringFout::LiftGeblokkeerd << QStringLiteral("Liftmechanisme is geblokkeerd");
    QTest::newRow("KoelingDefect")
        << LeveringFout::KoelingDefect
        << QStringLiteral("Koeling van drankautomaat is defect of buiten temperatuurbereik");
    QTest::newRow("IngredientOp")
        << LeveringFout::IngredientOp
        << QStringLiteral("Onvoldoende ingredienten voor koffiebereiding");
    QTest::newRow("BereidingMislukt")
        << LeveringFout::BereidingMislukt
        << QStringLiteral("Koffiezetgroep is defect of bereiding mislukt");
}

void TestSpiraalUitgifte::foutOmschrijvingVoorAlleFoutcodes()
{
    QFETCH(LeveringFout, fout);
    QFETCH(QString, verwacht);
    QCOMPARE(BasisUitgifte::foutOmschrijving(fout), verwacht.toStdString());
}

void TestSpiraalUitgifte::listenersOntvangenSuccesEnFoutEvents()
{
    TelLeveringListener tweedeListener;
    m_spiraal->voegListenerToe(tweedeListener);

    Vak vak("E1", "Mars");
    vak.voegProductToe("Mars");
    QVERIFY(m_spiraal->lever(vak));
    QCOMPARE(m_listener->getAantalGeleverd(), 1);
    QCOMPARE(tweedeListener.getAantalGeleverd(), 1);
    QCOMPARE(m_listener->getLaatsteVakCode(), std::string("E1"));
    QCOMPARE(m_listener->getLaatsteProductNaam(), std::string("Mars"));

    m_spiraal->verwijderListener(tweedeListener);
    m_spiraal->setSpiraalGeblokkeerd(true);
    vak.voegProductToe("Mars #2");
    QVERIFY(!m_spiraal->lever(vak));
    QCOMPARE(m_listener->getAantalMislukt(), 1);
    QCOMPARE(tweedeListener.getAantalMislukt(), 0);
    QCOMPARE(m_listener->getLaatsteFout(), LeveringFout::SpiraalGeblokkeerd);
}

QTEST_APPLESS_MAIN(TestSpiraalUitgifte)
#include "TestSpiraalUitgifte.moc"
