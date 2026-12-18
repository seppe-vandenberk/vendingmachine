#include "AchtergrondMuziek.h"
#include "MuziekBediening.h"
#include "NepAchtergrondSpeler.h"

#include <QSlider>
#include <QtTest>

#include <cmath>

// Unit tests voor MuziekBediening: vinkje en intensiteitsslider van de
// achtergrondmuziek sturen de AchtergrondSpeler aan.
class TestMuziekBediening : public QObject
{
    Q_OBJECT

private slots:
    void init(); // vóór elke test: verse speler en bediening
    void cleanup();

    void sliderBegintBijVolumeVanSpeler();
    void aanzettenStartMuziek();
    void uitzettenStoptMuziek();
    void sliderZetVolume_data();
    void sliderZetVolume();
    void sliderBlijftBinnen0Tot100();
    void sliderUitgeschakeldAlsMuziekUit();

private:
    std::unique_ptr<NepAchtergrondSpeler> m_speler;
    std::unique_ptr<AchtergrondMuziek> m_muziek;
    std::unique_ptr<MuziekBediening> m_bediening;
};

void TestMuziekBediening::init()
{
    m_speler = std::make_unique<NepAchtergrondSpeler>(0.12);
    m_muziek = std::make_unique<AchtergrondMuziek>();
    m_bediening = std::make_unique<MuziekBediening>(*m_speler, *m_muziek);
}

void TestMuziekBediening::cleanup()
{
    m_bediening.reset(); // eerst de widget, dan wat hij gebruikt
}

void TestMuziekBediening::sliderBegintBijVolumeVanSpeler()
{
    QCOMPARE(m_bediening->getIntensiteit(), 12);
}

void TestMuziekBediening::aanzettenStartMuziek()
{
    m_bediening->zetAan(true);
    QVERIFY(m_speler->isBezig());
    QCOMPARE(m_speler->getAantalStarts(), 1);
}

void TestMuziekBediening::uitzettenStoptMuziek()
{
    m_bediening->zetAan(true);
    m_bediening->zetAan(false);
    QVERIFY(!m_speler->isBezig());
}

void TestMuziekBediening::sliderZetVolume_data()
{
    QTest::addColumn<int>("procent");
    QTest::addColumn<double>("volume");
    QTest::newRow("stil") << 0 << 0.0;
    QTest::newRow("half") << 50 << 0.5;
    QTest::newRow("vol") << 100 << 1.0;
}

void TestMuziekBediening::sliderZetVolume()
{
    QFETCH(int, procent);
    QFETCH(double, volume);
    m_bediening->zetAan(true);
    m_bediening->zetIntensiteit(procent);
    QVERIFY(std::abs(m_speler->getVolume() - volume) < 1e-9);
    QCOMPARE(m_speler->getAantalStarts(), 1); // volume wijzigen herstart de muziek niet
}

void TestMuziekBediening::sliderBlijftBinnen0Tot100()
{
    m_bediening->zetIntensiteit(250);
    QCOMPARE(m_bediening->getIntensiteit(), 100);
    m_bediening->zetIntensiteit(-20);
    QCOMPARE(m_bediening->getIntensiteit(), 0);
}

void TestMuziekBediening::sliderUitgeschakeldAlsMuziekUit()
{
    m_bediening->zetAan(false);
    const auto *slider = m_bediening->findChild<QSlider *>();
    QVERIFY(slider);
    QVERIFY(!slider->isEnabled());
    m_bediening->zetAan(true);
    QVERIFY(slider->isEnabled());
}

QTEST_MAIN(TestMuziekBediening)
#include "TestMuziekBediening.moc"
