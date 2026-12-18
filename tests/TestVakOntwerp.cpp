#include "VakOntwerp.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor VakOntwerp (UC08 voorraad, UC09 prijzen).
class TestVakOntwerp : public QObject
{
    Q_OBJECT

private slots:
    void init();

    void legeCodeGooit();
    void nieuwVakIsLeegMetStandaardwaarden();

    // UC09 – prijzen
    void geldigePrijsWordtOvergenomen_data();
    void geldigePrijsWordtOvergenomen();
    void ongeldigePrijsGooitEnLaatPrijsOngewijzigd_data();
    void ongeldigePrijsGooitEnLaatPrijsOngewijzigd();

    // Product
    void productnaamVerliestRandspaties();
    void productLeegmakenZetVoorraadOpNul();

    // UC08 – voorraad en capaciteit
    void vulAanVultTotCapaciteit();
    void vulAanLaatLeegVakLeeg();
    void voorraadZonderProductGooit();
    void ongeldigeVoorraadGooit_data();
    void ongeldigeVoorraadGooit();
    void kleinereCapaciteitKortVoorraadIn();
    void ongeldigeCapaciteitGooit_data();
    void ongeldigeCapaciteitGooit();
    void uitverkochtAlsProductZonderVoorraad();

private:
    VakOntwerp m_vak{"A1"};
};

void TestVakOntwerp::init()
{
    m_vak = VakOntwerp("A1"); // elke test begint met een leeg vak
}

void TestVakOntwerp::legeCodeGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, VakOntwerp(""));
}

void TestVakOntwerp::nieuwVakIsLeegMetStandaardwaarden()
{
    QCOMPARE(m_vak.getCode(), std::string("A1"));
    QVERIFY(!m_vak.heeftProduct());
    QVERIFY(!m_vak.isUitverkocht());
    QCOMPARE(m_vak.getVoorraad(), 0);
    QCOMPARE(m_vak.getPrijsCent(), VakOntwerp::kStandaardPrijsCent);
    QCOMPARE(m_vak.getCapaciteit(), VakOntwerp::kStandaardCapaciteit);
}

void TestVakOntwerp::geldigePrijsWordtOvergenomen_data()
{
    QTest::addColumn<int>("prijsCent");
    QTest::newRow("kleinste prijs") << 5;
    QTest::newRow("gewone prijs") << 150;
    QTest::newRow("hoogste prijs") << VakOntwerp::kMaxPrijsCent;
}

void TestVakOntwerp::geldigePrijsWordtOvergenomen()
{
    QFETCH(int, prijsCent);
    m_vak.wijzigPrijs(prijsCent);
    QCOMPARE(m_vak.getPrijsCent(), prijsCent);
}

void TestVakOntwerp::ongeldigePrijsGooitEnLaatPrijsOngewijzigd_data()
{
    QTest::addColumn<int>("prijsCent");
    QTest::newRow("nul") << 0;
    QTest::newRow("negatief") << -5;
    QTest::newRow("geen veelvoud van 5 cent") << 123;
    QTest::newRow("te hoog") << VakOntwerp::kMaxPrijsCent + 5;
}

void TestVakOntwerp::ongeldigePrijsGooitEnLaatPrijsOngewijzigd()
{
    QFETCH(int, prijsCent);
    m_vak.wijzigPrijs(150);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_vak.wijzigPrijs(prijsCent));
    QCOMPARE(m_vak.getPrijsCent(), 150);
}

void TestVakOntwerp::productnaamVerliestRandspaties()
{
    m_vak.wijzigProduct("  Mars \t");
    QCOMPARE(m_vak.getProductNaam(), std::string("Mars"));
    QVERIFY(m_vak.heeftProduct());
}

void TestVakOntwerp::productLeegmakenZetVoorraadOpNul()
{
    m_vak.wijzigProduct("Mars");
    m_vak.vulAan();
    m_vak.wijzigProduct("   ");
    QVERIFY(!m_vak.heeftProduct());
    QCOMPARE(m_vak.getVoorraad(), 0);
}

void TestVakOntwerp::vulAanVultTotCapaciteit()
{
    m_vak.wijzigProduct("Mars");
    m_vak.wijzigVoorraad(2);
    m_vak.vulAan();
    QCOMPARE(m_vak.getVoorraad(), m_vak.getCapaciteit());
}

void TestVakOntwerp::vulAanLaatLeegVakLeeg()
{
    m_vak.vulAan();
    QCOMPARE(m_vak.getVoorraad(), 0);
}

void TestVakOntwerp::voorraadZonderProductGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_vak.wijzigVoorraad(3));
    QCOMPARE(m_vak.getVoorraad(), 0);
}

void TestVakOntwerp::ongeldigeVoorraadGooit_data()
{
    QTest::addColumn<int>("voorraad");
    QTest::newRow("negatief") << -1;
    QTest::newRow("boven capaciteit") << VakOntwerp::kStandaardCapaciteit + 1;
}

void TestVakOntwerp::ongeldigeVoorraadGooit()
{
    QFETCH(int, voorraad);
    m_vak.wijzigProduct("Mars");
    m_vak.wijzigVoorraad(4);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_vak.wijzigVoorraad(voorraad));
    QCOMPARE(m_vak.getVoorraad(), 4);
}

void TestVakOntwerp::kleinereCapaciteitKortVoorraadIn()
{
    m_vak.wijzigProduct("Mars");
    m_vak.vulAan();
    m_vak.wijzigCapaciteit(5);
    QCOMPARE(m_vak.getCapaciteit(), 5);
    QCOMPARE(m_vak.getVoorraad(), 5);
}

void TestVakOntwerp::ongeldigeCapaciteitGooit_data()
{
    QTest::addColumn<int>("capaciteit");
    QTest::newRow("nul") << 0;
    QTest::newRow("negatief") << -1;
    QTest::newRow("te groot") << VakOntwerp::kMaxCapaciteit + 1;
}

void TestVakOntwerp::ongeldigeCapaciteitGooit()
{
    QFETCH(int, capaciteit);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_vak.wijzigCapaciteit(capaciteit));
    QCOMPARE(m_vak.getCapaciteit(), VakOntwerp::kStandaardCapaciteit);
}

void TestVakOntwerp::uitverkochtAlsProductZonderVoorraad()
{
    m_vak.wijzigProduct("Mars");
    QVERIFY(m_vak.isUitverkocht());
    m_vak.vulAan();
    QVERIFY(!m_vak.isUitverkocht());
}

QTEST_APPLESS_MAIN(TestVakOntwerp)
#include "TestVakOntwerp.moc"
