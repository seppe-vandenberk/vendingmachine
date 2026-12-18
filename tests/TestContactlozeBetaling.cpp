#include "ContactlozeBetaling.h"
#include "NepTerminal.h"

#include <QtTest>

#include <stdexcept>

Q_DECLARE_METATYPE(TerminalAntwoord)

// Unit tests voor ContactlozeBetaling (UC02, UC05, UC06).
// Gebruikt NepTerminal in plaats van een echte Bancontact-terminal.
class TestContactlozeBetaling : public QObject
{
    Q_OBJECT

private slots:
    void init(); // vóór elke test: verse terminal en betaling

    // UC02 – betalen
    void goedgekeurdeBetaling();
    void geenWisselgeld();

    // UC06 – geweigerd of saldo te laag
    void geweigerdeBetaling_data();
    void geweigerdeBetaling();
    void opnieuwProberenNaWeigering();

    // UC05 – annuleren
    void annulerenNaAutorisatieGeeftReserveringVrij();
    void annulerenZonderAutorisatieRaaktTerminalNiet();

    // Controle & foutgevallen
    void verkeerdBedragWordtGeweigerd_data();
    void verkeerdBedragWordtGeweigerd();
    void geenBetalingBezig();
    void alBetaald();
    void voltooiTeVroegGooit();

private:
    std::unique_ptr<NepTerminal> m_terminal;
    std::unique_ptr<ContactlozeBetaling> m_betaling;
};

void TestContactlozeBetaling::init()
{
    m_terminal = std::make_unique<NepTerminal>();
    m_betaling = std::make_unique<ContactlozeBetaling>(*m_terminal);
}

void TestContactlozeBetaling::goedgekeurdeBetaling()
{
    m_betaling->start(250);
    m_betaling->ontvang(250);

    QCOMPARE(m_terminal->getLaatsteBedragCent(), 250);
    QCOMPARE(m_betaling->getLaatsteAntwoord(), TerminalAntwoord::Goedgekeurd);
    QVERIFY(m_betaling->isVoldaan());

    m_betaling->voltooi();
    QCOMPARE(m_terminal->getAantalBevestigingen(), 1);
    QVERIFY(!m_betaling->isBezig());
}

void TestContactlozeBetaling::geenWisselgeld()
{
    m_betaling->start(250);
    m_betaling->ontvang(250);
    QVERIFY(m_betaling->voltooi().empty());
}

void TestContactlozeBetaling::geweigerdeBetaling_data()
{
    QTest::addColumn<TerminalAntwoord>("antwoord");
    QTest::newRow("geweigerd") << TerminalAntwoord::Geweigerd;
    QTest::newRow("saldo te laag") << TerminalAntwoord::SaldoTeLaag;
}

void TestContactlozeBetaling::geweigerdeBetaling()
{
    QFETCH(TerminalAntwoord, antwoord);
    m_terminal->setAntwoord(antwoord);

    m_betaling->start(250);
    m_betaling->ontvang(250);

    QCOMPARE(m_betaling->getLaatsteAntwoord(), antwoord);
    QVERIFY(!m_betaling->isVoldaan());
    QVERIFY(m_betaling->isBezig());
    QCOMPARE(m_betaling->getResterendCent(), 250);
}

void TestContactlozeBetaling::opnieuwProberenNaWeigering()
{
    m_terminal->setAntwoord(TerminalAntwoord::Geweigerd);
    m_betaling->start(250);
    m_betaling->ontvang(250);

    m_terminal->setAntwoord(TerminalAntwoord::Goedgekeurd);
    QCOMPARE(m_betaling->controleer(250), BetalingControle::Aanvaard);
    m_betaling->ontvang(250);

    QVERIFY(m_betaling->isVoldaan());
    QCOMPARE(m_terminal->getAantalAutorisaties(), 2);
}

void TestContactlozeBetaling::annulerenNaAutorisatieGeeftReserveringVrij()
{
    m_betaling->start(250);
    m_betaling->ontvang(250);

    QVERIFY(m_betaling->annuleer().empty());
    QCOMPARE(m_terminal->getAantalAnnulaties(), 1);
    QCOMPARE(m_terminal->getAantalBevestigingen(), 0);
    QVERIFY(!m_betaling->isBezig());
}

void TestContactlozeBetaling::annulerenZonderAutorisatieRaaktTerminalNiet()
{
    m_betaling->start(250);
    m_betaling->annuleer();
    QCOMPARE(m_terminal->getAantalAnnulaties(), 0);
}

void TestContactlozeBetaling::verkeerdBedragWordtGeweigerd_data()
{
    QTest::addColumn<int>("bedragCent");
    QTest::newRow("te weinig") << 200;
    QTest::newRow("te veel") << 300;
    QTest::newRow("nul") << 0;
}

void TestContactlozeBetaling::verkeerdBedragWordtGeweigerd()
{
    QFETCH(int, bedragCent);
    m_betaling->start(250);

    QCOMPARE(m_betaling->controleer(bedragCent), BetalingControle::OngeldigBedrag);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_betaling->ontvang(bedragCent));
    QCOMPARE(m_terminal->getAantalAutorisaties(), 0);
}

void TestContactlozeBetaling::geenBetalingBezig()
{
    QCOMPARE(m_betaling->controleer(250), BetalingControle::GeenBetalingBezig);
}

void TestContactlozeBetaling::alBetaald()
{
    m_betaling->start(250);
    m_betaling->ontvang(250);
    QCOMPARE(m_betaling->controleer(250), BetalingControle::AlBetaald);
}

void TestContactlozeBetaling::voltooiTeVroegGooit()
{
    m_betaling->start(250);
    QVERIFY_THROWS_EXCEPTION(std::logic_error, m_betaling->voltooi());
    QCOMPARE(m_terminal->getAantalBevestigingen(), 0);
}

QTEST_APPLESS_MAIN(TestContactlozeBetaling)
#include "TestContactlozeBetaling.moc"
