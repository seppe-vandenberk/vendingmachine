#include "Uitgiftevak.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor Uitgiftevak (UC03 – product ontvangen en uitnemen).
class TestUitgiftevak : public QObject
{
    Q_OBJECT

private slots:
    void init();

    void nieuwUitgiftevakIsLeeg();
    void plaatsenEnUitnemenResetVak();
    void tweedeProductWeigerenAlsVakVolIs();
    void leegVakMakenAlsErNietsInZitDoetNiets();
    void legeProductnaamGooit();

private:
    Uitgiftevak m_uitgiftevak;
};

void TestUitgiftevak::init()
{
    m_uitgiftevak = Uitgiftevak();
}

void TestUitgiftevak::nieuwUitgiftevakIsLeeg()
{
    QVERIFY(!m_uitgiftevak.bevatProduct());
    QVERIFY(m_uitgiftevak.getVakCode().empty());
    QVERIFY(m_uitgiftevak.getProductNaam().empty());
    QVERIFY(m_uitgiftevak.getDetailMelding().empty());
}

void TestUitgiftevak::plaatsenEnUitnemenResetVak()
{
    QVERIFY(m_uitgiftevak.plaatsProduct("C1", "Latte", "met suiker"));
    QVERIFY(m_uitgiftevak.bevatProduct());
    QCOMPARE(m_uitgiftevak.getVakCode(), std::string("C1"));
    QCOMPARE(m_uitgiftevak.getProductNaam(), std::string("Latte"));
    QCOMPARE(m_uitgiftevak.getDetailMelding(), std::string("met suiker"));

    QCOMPARE(m_uitgiftevak.neemUit(), std::string("Latte"));
    QVERIFY(!m_uitgiftevak.bevatProduct());
    QVERIFY(m_uitgiftevak.getVakCode().empty());
    QVERIFY(m_uitgiftevak.getProductNaam().empty());
    QVERIFY(m_uitgiftevak.getDetailMelding().empty());
}

void TestUitgiftevak::tweedeProductWeigerenAlsVakVolIs()
{
    QVERIFY(m_uitgiftevak.plaatsProduct("C1", "Latte"));
    QVERIFY(!m_uitgiftevak.plaatsProduct("C2", "Espresso"));
    QCOMPARE(m_uitgiftevak.getVakCode(), std::string("C1"));
    QCOMPARE(m_uitgiftevak.getProductNaam(), std::string("Latte"));
}

void TestUitgiftevak::leegVakMakenAlsErNietsInZitDoetNiets()
{
    m_uitgiftevak.leegVak();
    QVERIFY(!m_uitgiftevak.bevatProduct());
    QVERIFY(m_uitgiftevak.neemUit().empty());
}

void TestUitgiftevak::legeProductnaamGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_uitgiftevak.plaatsProduct("A1", ""));
    QVERIFY(!m_uitgiftevak.bevatProduct());
}

QTEST_APPLESS_MAIN(TestUitgiftevak)
#include "TestUitgiftevak.moc"
