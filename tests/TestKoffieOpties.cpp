#include "KoffieOpties.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor KoffieOpties (UC07 – melk en suiker bij de koffie).
class TestKoffieOpties : public QObject
{
    Q_OBJECT

private slots:
    void init();

    // UC07 – standaard en geldige keuzes
    void standaardOptiesZijnNulZonderMeerprijs();
    void meerprijsBerekeningInEurocent_data();
    void meerprijsBerekeningInEurocent();
    void omschrijvingMetEnZonderProductnaam_data();
    void omschrijvingMetEnZonderProductnaam();

    // Validatie & foutgevallen
    void ongeldigMelkNiveauGooit_data();
    void ongeldigMelkNiveauGooit();
    void ongeldigSuikerNiveauGooit_data();
    void ongeldigSuikerNiveauGooit();
    void negatieveMeerprijsGooit();

private:
    KoffieOpties m_opties;
};

void TestKoffieOpties::init()
{
    m_opties = KoffieOpties();
}

void TestKoffieOpties::standaardOptiesZijnNulZonderMeerprijs()
{
    QCOMPARE(m_opties.getMelkNiveau(), 0);
    QCOMPARE(m_opties.getSuikerNiveau(), 0);
    QVERIFY(!m_opties.heeftSupplementen());
    QCOMPARE(m_opties.berekenMeerprijsCent(), 0);
    QCOMPARE(m_opties.omschrijving(), std::string("zonder supplementen"));
}

void TestKoffieOpties::meerprijsBerekeningInEurocent_data()
{
    QTest::addColumn<int>("melk");
    QTest::addColumn<int>("suiker");
    QTest::addColumn<int>("verwachteMeerprijs");
    QTest::newRow("geen supplementen") << 0 << 0 << 0;
    QTest::newRow("1 melk, 2 suiker") << 1 << 2 << 75;
    QTest::newRow("maximum 2 melk, 3 suiker") << 2 << 3 << 125;
}

void TestKoffieOpties::meerprijsBerekeningInEurocent()
{
    QFETCH(int, melk);
    QFETCH(int, suiker);
    QFETCH(int, verwachteMeerprijs);

    const KoffieOpties opties(melk, suiker);
    QCOMPARE(opties.getMelkNiveau(), melk);
    QCOMPARE(opties.getSuikerNiveau(), suiker);
    QCOMPARE(opties.berekenMeerprijsCent(), verwachteMeerprijs);
}

void TestKoffieOpties::omschrijvingMetEnZonderProductnaam_data()
{
    QTest::addColumn<QString>("productNaam");
    QTest::addColumn<int>("melk");
    QTest::addColumn<int>("suiker");
    QTest::addColumn<QString>("verwacht");
    QTest::newRow("Espresso zonder") << QStringLiteral("Espresso") << 0 << 0
                                     << QStringLiteral("Espresso");
    QTest::newRow("Espresso met") << QStringLiteral("Espresso") << 1 << 2
                                  << QStringLiteral("Espresso (melk: 1, suiker: 2)");
    QTest::newRow("Cappuccino met") << QStringLiteral("Cappuccino") << 2 << 1
                                    << QStringLiteral("Cappuccino (melk: 2, suiker: 1)");
    QTest::newRow("Zonder productnaam") << QString() << 1 << 0
                                        << QStringLiteral("melk: 1, suiker: 0");
}

void TestKoffieOpties::omschrijvingMetEnZonderProductnaam()
{
    QFETCH(QString, productNaam);
    QFETCH(int, melk);
    QFETCH(int, suiker);
    QFETCH(QString, verwacht);

    const KoffieOpties opties(melk, suiker);
    QCOMPARE(opties.omschrijving(productNaam.toStdString()), verwacht.toStdString());
}

void TestKoffieOpties::ongeldigMelkNiveauGooit_data()
{
    QTest::addColumn<int>("niveau");
    QTest::newRow("negatief") << -1;
    QTest::newRow("te hoog") << KoffieOpties::kMaxMelkNiveau + 1;
}

void TestKoffieOpties::ongeldigMelkNiveauGooit()
{
    QFETCH(int, niveau);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_opties.setMelkNiveau(niveau));
    QCOMPARE(m_opties.getMelkNiveau(), 0);
}

void TestKoffieOpties::ongeldigSuikerNiveauGooit_data()
{
    QTest::addColumn<int>("niveau");
    QTest::newRow("negatief") << -1;
    QTest::newRow("te hoog") << KoffieOpties::kMaxSuikerNiveau + 1;
}

void TestKoffieOpties::ongeldigSuikerNiveauGooit()
{
    QFETCH(int, niveau);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_opties.setSuikerNiveau(niveau));
    QCOMPARE(m_opties.getSuikerNiveau(), 0);
}

void TestKoffieOpties::negatieveMeerprijsGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, KoffieOpties(0, 0, -5));
}

QTEST_APPLESS_MAIN(TestKoffieOpties)
#include "TestKoffieOpties.moc"
