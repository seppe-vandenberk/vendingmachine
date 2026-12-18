#include "Geldbeheer.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor Geldbeheer (UC04, UC10, FR2).
class TestGeldbeheer : public QObject
{
    Q_OBJECT

private slots:
    void ongeldigeCapaciteitGooit();
    void nieuweBuisjesZijnLeeg();

    // UC10 – buisjes aanvullen
    void vulBuisjeAan();
    void vulBuisjeAanBovenCapaciteitGooit();
    void vulBuisjeAanMetOngeldigAantalGooit();

    // Storten
    void stortMuntInBuisje();
    void stortInKassaAlsBuisjeVol();
    void stortBiljetInKassa();

    // UC04 – wisselgeld
    void geefWisselgeldHaaltMuntenUitBuisjes();
    void geefWisselgeldZonderVoorraadGooit();
    void kanWisselgeldGevenHoudtRekeningMetExtraMunten();

    // UC10 – kassa legen
    void legeKassaGeeftInhoudEnMaaktLeeg();
};

void TestGeldbeheer::ongeldigeCapaciteitGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Geldbeheer(0));
}

void TestGeldbeheer::nieuweBuisjesZijnLeeg()
{
    const Geldbeheer geldbeheer;
    for (Munt munt : alleMunten) {
        QCOMPARE(geldbeheer.getAantalInBuisje(munt), 0);
    }
    QCOMPARE(geldbeheer.getKassaTotaalCent(), 0);
}

void TestGeldbeheer::vulBuisjeAan()
{
    Geldbeheer geldbeheer;
    geldbeheer.vulBuisjeAan(Munt::Cent50, 10);
    QCOMPARE(geldbeheer.getAantalInBuisje(Munt::Cent50), 10);
}

void TestGeldbeheer::vulBuisjeAanBovenCapaciteitGooit()
{
    Geldbeheer geldbeheer(5);
    geldbeheer.vulBuisjeAan(Munt::Euro1, 4);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, geldbeheer.vulBuisjeAan(Munt::Euro1, 2));
    QCOMPARE(geldbeheer.getAantalInBuisje(Munt::Euro1), 4);
}

void TestGeldbeheer::vulBuisjeAanMetOngeldigAantalGooit()
{
    Geldbeheer geldbeheer;
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, geldbeheer.vulBuisjeAan(Munt::Euro1, 0));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, geldbeheer.vulBuisjeAan(Munt::Euro1, -3));
}

void TestGeldbeheer::stortMuntInBuisje()
{
    Geldbeheer geldbeheer;
    geldbeheer.stort({100, 100, 20});
    QCOMPARE(geldbeheer.getAantalInBuisje(Munt::Euro1), 2);
    QCOMPARE(geldbeheer.getAantalInBuisje(Munt::Cent20), 1);
    QCOMPARE(geldbeheer.getKassaTotaalCent(), 0);
}

void TestGeldbeheer::stortInKassaAlsBuisjeVol()
{
    Geldbeheer geldbeheer(2);
    geldbeheer.vulBuisjeAan(Munt::Euro2, 2);
    geldbeheer.stort({200});
    QCOMPARE(geldbeheer.getAantalInBuisje(Munt::Euro2), 2);
    QCOMPARE(geldbeheer.getKassaTotaalCent(), 200);
}

void TestGeldbeheer::stortBiljetInKassa()
{
    Geldbeheer geldbeheer;
    geldbeheer.stort({1000});
    QCOMPARE(geldbeheer.getKassaTotaalCent(), 1000);
}

void TestGeldbeheer::geefWisselgeldHaaltMuntenUitBuisjes()
{
    Geldbeheer geldbeheer;
    geldbeheer.vulBuisjeAan(Munt::Cent50, 3);
    geldbeheer.vulBuisjeAan(Munt::Cent20, 3);

    QCOMPARE(geldbeheer.geefWisselgeld(70), (std::vector<int>{50, 20}));
    QCOMPARE(geldbeheer.getAantalInBuisje(Munt::Cent50), 2);
    QCOMPARE(geldbeheer.getAantalInBuisje(Munt::Cent20), 2);
}

void TestGeldbeheer::geefWisselgeldZonderVoorraadGooit()
{
    Geldbeheer geldbeheer;
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, geldbeheer.geefWisselgeld(50));
}

void TestGeldbeheer::kanWisselgeldGevenHoudtRekeningMetExtraMunten()
{
    const Geldbeheer geldbeheer;
    QVERIFY(!geldbeheer.kanWisselgeldGeven(50));
    QVERIFY(geldbeheer.kanWisselgeldGeven(50, {50}));
    QVERIFY(geldbeheer.kanWisselgeldGeven(0));
    QVERIFY(!geldbeheer.kanWisselgeldGeven(-10));
}

void TestGeldbeheer::legeKassaGeeftInhoudEnMaaktLeeg()
{
    Geldbeheer geldbeheer;
    geldbeheer.stort({500, 500, 2000});

    const std::map<int, int> inhoud = geldbeheer.legeKassa();
    QCOMPARE(inhoud.at(500), 2);
    QCOMPARE(inhoud.at(2000), 1);
    QCOMPARE(geldbeheer.getKassaTotaalCent(), 0);
}

QTEST_APPLESS_MAIN(TestGeldbeheer)
#include "TestGeldbeheer.moc"
