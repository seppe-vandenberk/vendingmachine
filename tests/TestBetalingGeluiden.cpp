#include "BetalingGeluiden.h"
#include "Briefgeldbetaling.h"
#include "ContactlozeBetaling.h"
#include "Muntbetaling.h"
#include "NepGeluidSpeler.h"
#include "NepTerminal.h"

#include <QtTest>

// Unit tests voor BetalingGeluiden: speelt elke betaalwijze het juiste deuntje,
// en klinkt het succesdeuntje alleen na een geslaagde betaling?
class TestBetalingGeluiden : public QObject
{
    Q_OBJECT

private slots:
    void init(); // vóór elke test: verse speler, geldbeheer en terminal

    void muntIngooienSpeeltMuntDeuntje();
    void biljetSpeeltBiljetDeuntje();
    void contactloosAkkoordSpeeltAkkoordDeuntje();
    void geweigerdeKaartSpeeltNiets();
    void annulerenSpeeltGeenSuccesDeuntje();
    void geweigerdeMuntSpeeltNiets();
    void verwijderdeListenerHoortNiets();

private:
    using Namen = std::vector<std::string>;

    std::unique_ptr<NepGeluidSpeler> m_speler;
    std::unique_ptr<BetalingGeluiden> m_geluiden;
    std::unique_ptr<Geldbeheer> m_geldbeheer;
    std::unique_ptr<NepTerminal> m_terminal;
};

void TestBetalingGeluiden::init()
{
    m_speler = std::make_unique<NepGeluidSpeler>();
    m_geluiden = std::make_unique<BetalingGeluiden>(*m_speler);
    m_geldbeheer = std::make_unique<Geldbeheer>();
    m_terminal = std::make_unique<NepTerminal>();
}

void TestBetalingGeluiden::muntIngooienSpeeltMuntDeuntje()
{
    Muntbetaling betaling(*m_geldbeheer);
    betaling.voegListenerToe(*m_geluiden);

    betaling.start(150);
    betaling.ontvang(100);
    betaling.ontvang(50);
    betaling.voltooi();

    QCOMPARE(m_speler->getGespeeld(),
             (Namen{"Munt ingeworpen", "Munt ingeworpen", "Betaling gelukt"}));
}

void TestBetalingGeluiden::biljetSpeeltBiljetDeuntje()
{
    Briefgeldbetaling betaling(*m_geldbeheer);
    betaling.voegListenerToe(*m_geluiden);

    betaling.start(500);
    betaling.ontvang(500);
    betaling.voltooi();

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Biljet opgeslorpt", "Betaling gelukt"}));
}

void TestBetalingGeluiden::contactloosAkkoordSpeeltAkkoordDeuntje()
{
    ContactlozeBetaling betaling(*m_terminal);
    betaling.voegListenerToe(*m_geluiden);

    betaling.start(250);
    betaling.ontvang(250);
    betaling.voltooi();

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Betaling akkoord", "Betaling gelukt"}));
}

void TestBetalingGeluiden::geweigerdeKaartSpeeltNiets()
{
    m_terminal->setAntwoord(TerminalAntwoord::Geweigerd);
    ContactlozeBetaling betaling(*m_terminal);
    betaling.voegListenerToe(*m_geluiden);

    betaling.start(250);
    betaling.ontvang(250);

    QVERIFY(m_speler->getGespeeld().empty());
}

void TestBetalingGeluiden::annulerenSpeeltGeenSuccesDeuntje()
{
    Muntbetaling betaling(*m_geldbeheer);
    betaling.voegListenerToe(*m_geluiden);

    betaling.start(150);
    betaling.ontvang(100);
    betaling.annuleer();

    QCOMPARE(m_speler->getGespeeld(), (Namen{"Munt ingeworpen"}));
}

void TestBetalingGeluiden::geweigerdeMuntSpeeltNiets()
{
    Muntbetaling betaling(*m_geldbeheer);
    betaling.voegListenerToe(*m_geluiden);

    betaling.start(150);
    QCOMPARE(betaling.controleer(3), BetalingControle::OngeldigBedrag);

    QVERIFY(m_speler->getGespeeld().empty());
}

void TestBetalingGeluiden::verwijderdeListenerHoortNiets()
{
    Muntbetaling betaling(*m_geldbeheer);
    betaling.voegListenerToe(*m_geluiden);
    betaling.verwijderListener(*m_geluiden);

    betaling.start(100);
    betaling.ontvang(100);
    betaling.voltooi();

    QVERIFY(m_speler->getGespeeld().empty());
}

QTEST_APPLESS_MAIN(TestBetalingGeluiden)
#include "TestBetalingGeluiden.moc"
