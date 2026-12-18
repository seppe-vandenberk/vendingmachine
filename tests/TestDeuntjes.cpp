#include "AchtergrondMuziek.h"
#include "AkkoordDeuntje.h"
#include "BiljetDeuntje.h"
#include "MuntDeuntje.h"
#include "SuccesDeuntje.h"
#include "Toon.h"

#include <QtTest>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>

// Unit tests voor de deuntjes en hun bouwstenen (Toon, Deuntje).
class TestDeuntjes : public QObject
{
    Q_OBJECT

private slots:
    // Toon
    void frequentieVanMidi_data();
    void frequentieVanMidi();
    void ongeldigeToonGooit();

    // Elk deuntje is hoorbaar, clipt niet en heeft de juiste lengte
    void muntDeuntjeIsGeldig();
    void biljetDeuntjeIsGeldig();
    void akkoordDeuntjeIsGeldig();
    void succesDeuntjeIsGeldig();
    void achtergrondMuziekIsGeldig();

    // Achtergrondmuziek
    void achtergrondMuziekPastInEenLoop();
    void achtergrondMuziekLooptNaadloos();
    void achtergrondMuziekIsRustig();

    // Karakter van de deuntjes
    void muntIsKortEnBiljetLanger();
    void succesDeuntjeEindigtMetBamBam();
    void succesDeuntjeWachtTweeSecondenVoorBamBam();
    void genererenIsDeterministisch();
    void ongeldigeSampleRateGooit();

private:
    static constexpr int sampleRate = 44100;

    // Gedeelde controle: hoorbaar, binnen [-1, 1], lengte = duur × sampleRate.
    void controleerGeldigeAudio(const Deuntje &deuntje);
    static float piek(const std::vector<float> &samples, std::size_t van, std::size_t tot);
};

void TestDeuntjes::frequentieVanMidi_data()
{
    QTest::addColumn<int>("midi");
    QTest::addColumn<double>("verwachtHz");
    QTest::newRow("A4") << 69 << 440.0;
    QTest::newRow("A5") << 81 << 880.0;
    QTest::newRow("A3") << 57 << 220.0;
}

void TestDeuntjes::frequentieVanMidi()
{
    QFETCH(int, midi);
    QFETCH(double, verwachtHz);
    QVERIFY(std::abs(Toon::frequentieVanMidi(midi) - verwachtHz) < 1e-9);
}

void TestDeuntjes::ongeldigeToonGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Toon(0.0, 1.0, 0.5));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Toon(440.0, 0.0, 0.5));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Toon(440.0, 1.0, 1.5));
}

void TestDeuntjes::controleerGeldigeAudio(const Deuntje &deuntje)
{
    const std::vector<float> samples = deuntje.genereer(sampleRate);

    QCOMPARE(samples.size(),
             static_cast<std::size_t>(std::ceil(deuntje.getDuurSec() * sampleRate)));
    const float maximum = piek(samples, 0, samples.size());
    QVERIFY2(maximum > 0.1f, "deuntje is (bijna) stil");
    QVERIFY2(maximum <= 1.0f, "deuntje clipt");
    QVERIFY(!deuntje.getNaam().empty());
}

void TestDeuntjes::muntDeuntjeIsGeldig()
{
    controleerGeldigeAudio(MuntDeuntje());
}

void TestDeuntjes::biljetDeuntjeIsGeldig()
{
    controleerGeldigeAudio(BiljetDeuntje());
}

void TestDeuntjes::akkoordDeuntjeIsGeldig()
{
    controleerGeldigeAudio(AkkoordDeuntje());
}

void TestDeuntjes::succesDeuntjeIsGeldig()
{
    controleerGeldigeAudio(SuccesDeuntje());
}

void TestDeuntjes::achtergrondMuziekIsGeldig()
{
    controleerGeldigeAudio(AchtergrondMuziek());
}

void TestDeuntjes::achtergrondMuziekPastInEenLoop()
{
    const AchtergrondMuziek muziek;
    QVERIFY(muziek.getDuurSec() <= AchtergrondMuziek::loopSec);
    QVERIFY(muziek.getDuurSec() > AchtergrondMuziek::loopSec - 0.5); // geen lange stilte
}

void TestDeuntjes::achtergrondMuziekLooptNaadloos()
{
    // Op de naad (eerste en laatste milliseconde) bijna stil: bij het
    // herhalen springt de golf niet, dus geen klik.
    const std::vector<float> samples = AchtergrondMuziek().genereer(sampleRate);
    const std::size_t eenMs = sampleRate / 1000;
    QVERIFY(piek(samples, 0, eenMs) < 0.02f);
    QVERIFY(piek(samples, samples.size() - eenMs, samples.size()) < 0.02f);
}

void TestDeuntjes::achtergrondMuziekIsRustig()
{
    // Geen drums of harde pieken: rustiger dan het succesdeuntje.
    const float muziek = piek(AchtergrondMuziek().genereer(sampleRate), 0, SIZE_MAX);
    const float succes = piek(SuccesDeuntje().genereer(sampleRate), 0, SIZE_MAX);
    QVERIFY(muziek < succes);
}

void TestDeuntjes::muntIsKortEnBiljetLanger()
{
    const MuntDeuntje munt;
    const BiljetDeuntje biljet;
    QVERIFY(munt.getDuurSec() < 1.0);
    QVERIFY(biljet.getDuurSec() > munt.getDuurSec());
}

void TestDeuntjes::succesDeuntjeEindigtMetBamBam()
{
    // De BAM's zijn de luidste momenten.
    const SuccesDeuntje deuntje;
    const std::vector<float> samples = deuntje.genereer(sampleRate);
    const auto sampleOp = [](double sec) { return static_cast<std::size_t>(sec * sampleRate); };
    const double achtste = SuccesDeuntje::achtsteSec;

    const float melodie = piek(samples, 0, sampleOp(15 * achtste));
    const double bam1 = SuccesDeuntje::bamStartSec(0);
    const double bam2 = SuccesDeuntje::bamStartSec(1);

    QVERIFY(piek(samples, sampleOp(bam1), sampleOp(bam1 + achtste / 2)) > melodie);
    QVERIFY(piek(samples, sampleOp(bam2), sampleOp(bam2 + achtste / 2)) > melodie);
}

void TestDeuntjes::succesDeuntjeWachtTweeSecondenVoorBamBam()
{
    const SuccesDeuntje deuntje;
    const double eindeMelodie = 16 * SuccesDeuntje::achtsteSec; // na de laatste maat
    const double bam1 = SuccesDeuntje::bamStartSec(0);

    QVERIFY(std::abs(bam1 - eindeMelodie - 2.0) < 1e-9);

    // Na het uitsterven van de laatste noot (0,5 s) is het stil tot de BAM.
    const std::vector<float> samples = deuntje.genereer(sampleRate);
    const auto sampleOp = [](double sec) { return static_cast<std::size_t>(sec * sampleRate); };
    QVERIFY(piek(samples, sampleOp(eindeMelodie + 0.5), sampleOp(bam1)) < 0.02f);
}

void TestDeuntjes::genererenIsDeterministisch()
{
    const BiljetDeuntje deuntje; // bevat ruis
    QCOMPARE(deuntje.genereer(sampleRate), deuntje.genereer(sampleRate));
}

void TestDeuntjes::ongeldigeSampleRateGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, MuntDeuntje().genereer(0));
}

float TestDeuntjes::piek(const std::vector<float> &samples, std::size_t van, std::size_t tot)
{
    float maximum = 0.0f;
    for (std::size_t i = van; i < std::min(tot, samples.size()); ++i) {
        maximum = std::max(maximum, std::abs(samples[i]));
    }
    return maximum;
}

QTEST_APPLESS_MAIN(TestDeuntjes)
#include "TestDeuntjes.moc"
