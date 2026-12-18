#include "Briefgeldbetaling.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor Briefgeldbetaling (UC02, UC04, UC05, UC06, FR2, FR4).
class TestBriefgeldbetaling : public QObject
{
    Q_OBJECT

private slots:
    void init(); // vóór elke test: verse automaat

    // UC02 – betalen
    void geldigBiljetWordtAanvaard_data();
    void geldigBiljetWordtAanvaard();
    void biljetGaatNaarKassa();

    // UC06 – te weinig geld
    void teWeinigBetaaldToontResterend();

    // UC04 – wisselgeld in munten
    void wisselgeldKomtInMunten();

    // FR2 – gepast betalen
    void biljetGeweigerdAlsGeenWisselgeld();

    // UC05 / FR4 – annuleren
    void annulerenGeeftBiljettenTerug();

    // Controle & foutgevallen
    void ongeldigBiljetWordtGeweigerd_data();
    void ongeldigBiljetWordtGeweigerd();
    void geenBetalingBezig();
    void voltooiTeVroegGooit();

private:
    std::unique_ptr<Geldbeheer> m_geldbeheer;
    std::unique_ptr<Briefgeldbetaling> m_betaling;
};

using Coupures = std::vector<int>;

void TestBriefgeldbetaling::init()
{
    m_geldbeheer = std::make_unique<Geldbeheer>();
    m_betaling = std::make_unique<Briefgeldbetaling>(*m_geldbeheer);
}

void TestBriefgeldbetaling::geldigBiljetWordtAanvaard_data()
{
    QTest::addColumn<int>("bedragCent");
    QTest::newRow("5 euro") << 500;
    QTest::newRow("10 euro") << 1000;
    QTest::newRow("20 euro") << 2000;
}

void TestBriefgeldbetaling::geldigBiljetWordtAanvaard()
{
    QFETCH(int, bedragCent);
    m_betaling->start(bedragCent); // exact bedrag: geen wisselgeld nodig
    QCOMPARE(m_betaling->controleer(bedragCent), BetalingControle::Aanvaard);
}

void TestBriefgeldbetaling::biljetGaatNaarKassa()
{
    m_betaling->start(500);
    m_betaling->ontvang(500);
    QVERIFY(m_betaling->voltooi().empty());
    QCOMPARE(m_geldbeheer->getKassaTotaalCent(), 500);
}

void TestBriefgeldbetaling::teWeinigBetaaldToontResterend()
{
    m_betaling->start(1200);
    m_betaling->ontvang(1000);
    QVERIFY(!m_betaling->isVoldaan());
    QCOMPARE(m_betaling->getResterendCent(), 200);
}

void TestBriefgeldbetaling::wisselgeldKomtInMunten()
{
    m_geldbeheer->vulBuisjeAan(Munt::Euro1, 5);
    m_geldbeheer->vulBuisjeAan(Munt::Cent50, 5);

    m_betaling->start(350);
    m_betaling->ontvang(500);

    QCOMPARE(m_betaling->voltooi(), (Coupures{100, 50}));
    QCOMPARE(m_geldbeheer->getKassaTotaalCent(), 500);
}

void TestBriefgeldbetaling::biljetGeweigerdAlsGeenWisselgeld()
{
    m_betaling->start(350); // buisjes leeg → 1,50 terug kan niet
    QCOMPARE(m_betaling->controleer(500), BetalingControle::GepastBetalen);
}

void TestBriefgeldbetaling::annulerenGeeftBiljettenTerug()
{
    m_betaling->start(1500);
    m_betaling->ontvang(1000);

    QCOMPARE(m_betaling->annuleer(), (Coupures{1000}));
    QVERIFY(!m_betaling->isBezig());
    QCOMPARE(m_geldbeheer->getKassaTotaalCent(), 0);
}

void TestBriefgeldbetaling::ongeldigBiljetWordtGeweigerd_data()
{
    QTest::addColumn<int>("bedragCent");
    QTest::newRow("munt van 2 euro") << 200;
    QTest::newRow("50 euro") << 5000;
    QTest::newRow("onbestaand biljet") << 700;
}

void TestBriefgeldbetaling::ongeldigBiljetWordtGeweigerd()
{
    QFETCH(int, bedragCent);
    m_betaling->start(100);
    QCOMPARE(m_betaling->controleer(bedragCent), BetalingControle::OngeldigBedrag);
}

void TestBriefgeldbetaling::geenBetalingBezig()
{
    QCOMPARE(m_betaling->controleer(500), BetalingControle::GeenBetalingBezig);
}

void TestBriefgeldbetaling::voltooiTeVroegGooit()
{
    m_betaling->start(1000);
    m_betaling->ontvang(500);
    QVERIFY_THROWS_EXCEPTION(std::logic_error, m_betaling->voltooi());
}

QTEST_APPLESS_MAIN(TestBriefgeldbetaling)
#include "TestBriefgeldbetaling.moc"
