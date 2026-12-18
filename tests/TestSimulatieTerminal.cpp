#include "SimulatieTerminal.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor SimulatieTerminal.
class TestSimulatieTerminal : public QObject
{
    Q_OBJECT

private slots:
    void keurtStandaardGoed();
    void volgendAntwoordGeldtEenKeer();
    void bevestigenWistReservering();
    void annulerenWistReservering();
    void weigeringMaaktGeenReservering();
    void ongeldigBedragGooit();
};

void TestSimulatieTerminal::keurtStandaardGoed()
{
    SimulatieTerminal terminal;
    QCOMPARE(terminal.autoriseer(250), TerminalAntwoord::Goedgekeurd);
    QVERIFY(terminal.heeftReservering());
}

void TestSimulatieTerminal::volgendAntwoordGeldtEenKeer()
{
    SimulatieTerminal terminal;
    terminal.setVolgendAntwoord(TerminalAntwoord::SaldoTeLaag);
    QCOMPARE(terminal.autoriseer(250), TerminalAntwoord::SaldoTeLaag);
    QCOMPARE(terminal.autoriseer(250), TerminalAntwoord::Goedgekeurd);
}

void TestSimulatieTerminal::bevestigenWistReservering()
{
    SimulatieTerminal terminal;
    terminal.autoriseer(250);
    terminal.bevestig();
    QVERIFY(!terminal.heeftReservering());
}

void TestSimulatieTerminal::annulerenWistReservering()
{
    SimulatieTerminal terminal;
    terminal.autoriseer(250);
    terminal.annuleer();
    QVERIFY(!terminal.heeftReservering());
}

void TestSimulatieTerminal::weigeringMaaktGeenReservering()
{
    SimulatieTerminal terminal;
    terminal.setVolgendAntwoord(TerminalAntwoord::Geweigerd);
    terminal.autoriseer(250);
    QVERIFY(!terminal.heeftReservering());
}

void TestSimulatieTerminal::ongeldigBedragGooit()
{
    SimulatieTerminal terminal;
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, terminal.autoriseer(0));
}

QTEST_APPLESS_MAIN(TestSimulatieTerminal)
#include "TestSimulatieTerminal.moc"
