#include "Muntbetaling.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor Muntbetaling (UC02, UC04, UC05, UC06, FR2, FR4).
class TestMuntbetaling : public QObject
{
    Q_OBJECT

private slots:
    void init(); // vóór elke test: verse automaat

    // UC02 – betalen
    void exactBetalen();
    void ingeworpenMuntenGaanNaarBuisjes();
    void werktViaBetalingInterface();

    // UC06 – te weinig geld
    void teWeinigBetaaldToontResterend();

    // UC04 – wisselgeld
    void overbetalenGeeftWisselgeld();

    // FR2 – gepast betalen
    void muntGeweigerdAlsGeenWisselgeld();
    void eigenMuntenTellenMeeAlsWisselgeld();

    // UC05 / FR4 – annuleren
    void annulerenGeeftExactDezelfdeMunten();

    // Controle & foutgevallen
    void ongeldigeMuntWordtGeweigerd_data();
    void ongeldigeMuntWordtGeweigerd();
    void geenBetalingBezig();
    void alBetaald();
    void ontvangGeweigerdeMuntGooit();
    void voltooiTeVroegGooit();
    void startTerwijlBezigGooit();
    void startMetOngeldigBedragGooit_data();
    void startMetOngeldigBedragGooit();

private:
    std::unique_ptr<Geldbeheer> m_geldbeheer;
    std::unique_ptr<Muntbetaling> m_betaling;
};

using Munten = std::vector<int>;

void TestMuntbetaling::init()
{
    m_geldbeheer = std::make_unique<Geldbeheer>();
    m_betaling = std::make_unique<Muntbetaling>(*m_geldbeheer);
}

void TestMuntbetaling::exactBetalen()
{
    m_betaling->start(150);
    m_betaling->ontvang(100);
    m_betaling->ontvang(50);

    QVERIFY(m_betaling->isVoldaan());
    QVERIFY(m_betaling->voltooi().empty());
    QVERIFY(!m_betaling->isBezig());
}

void TestMuntbetaling::ingeworpenMuntenGaanNaarBuisjes()
{
    m_betaling->start(150);
    m_betaling->ontvang(100);
    m_betaling->ontvang(50);
    QCOMPARE(m_geldbeheer->getAantalInBuisje(Munt::Euro1), 0); // nog in escrow

    m_betaling->voltooi();
    QCOMPARE(m_geldbeheer->getAantalInBuisje(Munt::Euro1), 1);
    QCOMPARE(m_geldbeheer->getAantalInBuisje(Munt::Cent50), 1);
}

void TestMuntbetaling::werktViaBetalingInterface()
{
    m_geldbeheer->vulBuisjeAan(Munt::Cent10, 5);
    Betaling &betaling = *m_betaling;

    betaling.start(90);
    betaling.ontvang(100);
    QCOMPARE(betaling.voltooi(), (Munten{10}));
}

void TestMuntbetaling::teWeinigBetaaldToontResterend()
{
    m_betaling->start(180);
    m_betaling->ontvang(100);

    QVERIFY(!m_betaling->isVoldaan());
    QCOMPARE(m_betaling->getOntvangenCent(), 100);
    QCOMPARE(m_betaling->getResterendCent(), 80);
}

void TestMuntbetaling::overbetalenGeeftWisselgeld()
{
    m_geldbeheer->vulBuisjeAan(Munt::Cent50, 1);
    m_geldbeheer->vulBuisjeAan(Munt::Cent20, 3);

    m_betaling->start(140);
    m_betaling->ontvang(200);

    QCOMPARE(m_betaling->voltooi(), (Munten{20, 20, 20}));
    QCOMPARE(m_geldbeheer->getAantalInBuisje(Munt::Cent20), 0);
    QCOMPARE(m_geldbeheer->getAantalInBuisje(Munt::Euro2), 1);
}

void TestMuntbetaling::muntGeweigerdAlsGeenWisselgeld()
{
    m_betaling->start(150);
    QCOMPARE(m_betaling->controleer(200), BetalingControle::GepastBetalen);
}

void TestMuntbetaling::eigenMuntenTellenMeeAlsWisselgeld()
{
    // Buisjes leeg; de klant heeft al 50c ingeworpen voor een product van 1 euro.
    m_betaling->start(100);
    m_betaling->ontvang(50);

    QCOMPARE(m_betaling->controleer(50), BetalingControle::Aanvaard);
    QCOMPARE(m_betaling->controleer(200), BetalingControle::GepastBetalen); // 150 terug
}

void TestMuntbetaling::annulerenGeeftExactDezelfdeMunten()
{
    m_betaling->start(300);
    m_betaling->ontvang(20);
    m_betaling->ontvang(100);
    m_betaling->ontvang(5);

    QCOMPARE(m_betaling->annuleer(), (Munten{20, 100, 5}));
    QVERIFY(!m_betaling->isBezig());
    QCOMPARE(m_betaling->getOntvangenCent(), 0);
    QCOMPARE(m_geldbeheer->getAantalInBuisje(Munt::Euro1), 0); // niets gestort
}

void TestMuntbetaling::ongeldigeMuntWordtGeweigerd_data()
{
    QTest::addColumn<int>("bedragCent");
    QTest::newRow("1 cent") << 1;
    QTest::newRow("2 cent") << 2;
    QTest::newRow("nul") << 0;
    QTest::newRow("negatief") << -100;
    QTest::newRow("biljet van 5 euro") << 500;
}

void TestMuntbetaling::ongeldigeMuntWordtGeweigerd()
{
    QFETCH(int, bedragCent);
    m_betaling->start(100);
    QCOMPARE(m_betaling->controleer(bedragCent), BetalingControle::OngeldigBedrag);
}

void TestMuntbetaling::geenBetalingBezig()
{
    QCOMPARE(m_betaling->controleer(100), BetalingControle::GeenBetalingBezig);
}

void TestMuntbetaling::alBetaald()
{
    m_betaling->start(100);
    m_betaling->ontvang(100);
    QCOMPARE(m_betaling->controleer(5), BetalingControle::AlBetaald);
}

void TestMuntbetaling::ontvangGeweigerdeMuntGooit()
{
    m_betaling->start(150);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_betaling->ontvang(200));
    QCOMPARE(m_betaling->getOntvangenCent(), 0);
}

void TestMuntbetaling::voltooiTeVroegGooit()
{
    m_betaling->start(100);
    m_betaling->ontvang(50);
    QVERIFY_THROWS_EXCEPTION(std::logic_error, m_betaling->voltooi());
}

void TestMuntbetaling::startTerwijlBezigGooit()
{
    m_betaling->start(100);
    QVERIFY_THROWS_EXCEPTION(std::logic_error, m_betaling->start(200));
}

void TestMuntbetaling::startMetOngeldigBedragGooit_data()
{
    QTest::addColumn<int>("bedragCent");
    QTest::newRow("nul") << 0;
    QTest::newRow("negatief") << -50;
}

void TestMuntbetaling::startMetOngeldigBedragGooit()
{
    QFETCH(int, bedragCent);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_betaling->start(bedragCent));
}

QTEST_APPLESS_MAIN(TestMuntbetaling)
#include "TestMuntbetaling.moc"
