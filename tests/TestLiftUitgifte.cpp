#include "LiftUitgifte.h"
#include "Productuitgifte.h"
#include "TelLeveringListener.h"
#include "Vak.h"

#include <QtTest>

#include <limits>
#include <memory>
#include <stdexcept>

// Unit tests voor LiftUitgifte (UC03, FR1, FR3, UC11).
class TestLiftUitgifte : public QObject
{
    Q_OBJECT

private slots:
    void init();

    // UC03 – drankautomaat levering
    void liftLevertGekoeldDrankjeViaInterface();
    void liftWeigertLeegVak();

    // FR1 / FR3 – hardware- en koelingcontroles
    void liftWeigertBijDefecteKoeling();
    void liftControleertTemperatuurbereik_data();
    void liftControleertTemperatuurbereik();
    void liftValideertOngeldigeTemperatuurEnBereik();
    void liftWeigertBijGeblokkeerdeLift();

    // UC11 – listener & foutprioriteit
    void liftMeldtGeblokkeerdVoorKoelingDefect();

private:
    std::unique_ptr<LiftUitgifte> m_lift;
    std::unique_ptr<TelLeveringListener> m_listener;
};

void TestLiftUitgifte::init()
{
    m_lift = std::make_unique<LiftUitgifte>();
    m_listener = std::make_unique<TelLeveringListener>();
    m_lift->setListener(m_listener.get());
}

void TestLiftUitgifte::liftLevertGekoeldDrankjeViaInterface()
{
    Productuitgifte &uitgifte = *m_lift;
    Vak vak("C1", "Cola");
    vak.voegProductToe("Cola 33cl");

    QVERIFY(m_lift->isKoelingOk());
    QVERIFY(uitgifte.kanLeveren(vak));
    QVERIFY(uitgifte.lever(vak));
    QCOMPARE(m_lift->getLaatsteFout(), LeveringFout::GeenFout);
    QCOMPARE(m_lift->getLaatstGeleverdProduct(), std::string("Cola 33cl"));
    QCOMPARE(vak.voorraadAantal(), 0);
}

void TestLiftUitgifte::liftWeigertLeegVak()
{
    Vak leeg("C2", "Fanta");
    QVERIFY(!m_lift->kanLeveren(leeg));
    QVERIFY(!m_lift->lever(leeg));
    QCOMPARE(m_lift->getLaatsteFout(), LeveringFout::VakLeeg);
}

void TestLiftUitgifte::liftWeigertBijDefecteKoeling()
{
    Vak vak("C3", "Sprite");
    vak.voegProductToe("Sprite");

    m_lift->setKoelingOk(false);
    QVERIFY(!m_lift->isKoelingOk());
    QVERIFY(!m_lift->lever(vak));
    QCOMPARE(m_lift->getLaatsteFout(), LeveringFout::KoelingDefect);
    QCOMPARE(vak.voorraadAantal(), 1);
}

void TestLiftUitgifte::liftControleertTemperatuurbereik_data()
{
    QTest::addColumn<double>("temperatuurC");
    QTest::addColumn<bool>("verwachtOk");
    QTest::newRow("ondergrens 0.0") << 0.0 << true;
    QTest::newRow("normaal 4.0") << 4.0 << true;
    QTest::newRow("bovengrens 8.0") << 8.0 << true;
    QTest::newRow("te koud -0.5") << -0.5 << false;
    QTest::newRow("te warm 8.1") << 8.1 << false;
}

void TestLiftUitgifte::liftControleertTemperatuurbereik()
{
    QFETCH(double, temperatuurC);
    QFETCH(bool, verwachtOk);

    Vak vak("C4", "Ice Tea");
    vak.voegProductToe("Ice Tea");

    m_lift->setTemperatuur(temperatuurC);
    QCOMPARE(m_lift->getTemperatuur(), temperatuurC);
    QCOMPARE(m_lift->isKoelingOk(), verwachtOk);
    QCOMPARE(m_lift->lever(vak), verwachtOk);
    QCOMPARE(m_lift->getLaatsteFout(),
             verwachtOk ? LeveringFout::GeenFout : LeveringFout::KoelingDefect);
}

void TestLiftUitgifte::liftValideertOngeldigeTemperatuurEnBereik()
{
    const LiftUitgifte customLift(2.0);
    QCOMPARE(customLift.getMaxTemperatuur(), 2.0);
    QCOMPARE(customLift.getTemperatuur(), 2.0);
    QVERIFY(customLift.isKoelingOk());

    QVERIFY_THROWS_EXCEPTION(std::invalid_argument,
                             m_lift->setTemperatuur(std::numeric_limits<double>::quiet_NaN()));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument,
                             m_lift->setTemperatuur(std::numeric_limits<double>::infinity()));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, LiftUitgifte(2.0, 5.0));
}

void TestLiftUitgifte::liftWeigertBijGeblokkeerdeLift()
{
    Vak vak("C5", "Water");
    vak.voegProductToe("Water 50cl");

    m_lift->setLiftGeblokkeerd(true);
    QVERIFY(m_lift->isLiftGeblokkeerd());
    QVERIFY(!m_lift->lever(vak));
    QCOMPARE(m_lift->getLaatsteFout(), LeveringFout::LiftGeblokkeerd);
    QCOMPARE(vak.voorraadAantal(), 1);
}

void TestLiftUitgifte::liftMeldtGeblokkeerdVoorKoelingDefect()
{
    Vak vak("E1", "Lipton");
    vak.voegProductToe("Lipton Ice Tea");

    m_lift->setLiftGeblokkeerd(true);
    m_lift->setKoelingOk(false);

    QVERIFY(!m_lift->lever(vak));
    QCOMPARE(m_listener->getAantalMislukt(), 1);
    QCOMPARE(m_listener->getLaatsteFout(), LeveringFout::LiftGeblokkeerd);
    QCOMPARE(m_listener->getLaatsteOmschrijving(), std::string("Liftmechanisme is geblokkeerd"));
}

QTEST_APPLESS_MAIN(TestLiftUitgifte)
#include "TestLiftUitgifte.moc"
