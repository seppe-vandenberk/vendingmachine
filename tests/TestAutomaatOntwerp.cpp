#include "AfmeldendeListener.h"
#include "AutomaatOntwerp.h"
#include "TelListener.h"

#include <QtTest>

#include <memory>
#include <stdexcept>

// Unit tests voor AutomaatOntwerp (FR6 configurator, UC02 betaalwijzen,
// UC08 voorraad, UC09 prijzen).
class TestAutomaatOntwerp : public QObject
{
    Q_OBJECT

private slots:
    void init();

    // Aanmaken
    void ongeldigeConstructorInvoerGooit_data();
    void ongeldigeConstructorInvoerGooit();
    void vakkenWordenRijPerRijGenummerd();
    void codeVoorBuitenDeAutomaatGooit();
    void onbekendVakGooit();

    // Afmetingen
    void groterMakenBehoudtBestaandeVakken();
    void kleinerMakenVerwijdertVakkenBuitenDeAutomaat();
    void ongeldigeAfmetingenGooienEnLatenOntwerpOngewijzigd_data();
    void ongeldigeAfmetingenGooienEnLatenOntwerpOngewijzigd();

    // UC02 – betaalwijzen
    void biedtStandaardAlleBetaalwijzenAan();
    void betaalwijzeUitEnWeerAanZetten();
    void laatsteBetaalwijzeUitzettenGooit();

    // UC08 / UC09 – vakken via het ontwerp
    void prijsWijzigenVanVak();
    void vulAllesAanVultEnkelVakkenMetProduct();

    // FR6 – Observer
    void elkeWijzigingVerwittigtListeners();
    void koffieOptiesEnkelBijKoffieautomaat();
    void ongeldigeWijzigingVerwittigtNiemand();
    void dubbelAanmeldenVerwittigtMaarEenKeer();
    void afgemeldeListenerWordtNietMeerVerwittigd();
    void listenerMagZichTijdensVerwittigenAfmelden();

private:
    std::unique_ptr<AutomaatOntwerp> m_ontwerp;
    std::unique_ptr<TelListener> m_teller;
};

void TestAutomaatOntwerp::init()
{
    m_ontwerp = std::make_unique<AutomaatOntwerp>("Test", Leveringssysteem::Spiraal,
                                                  0x123456, 2, 3);
    m_teller = std::make_unique<TelListener>();
    m_ontwerp->voegListenerToe(*m_teller);
}

void TestAutomaatOntwerp::ongeldigeConstructorInvoerGooit_data()
{
    QTest::addColumn<QString>("naam");
    QTest::addColumn<quint32>("kleur");
    QTest::addColumn<int>("rijen");
    QTest::addColumn<int>("kolommen");
    QTest::newRow("lege naam") << QString() << quint32(0x000000) << 2 << 2;
    QTest::newRow("naam met enkel spaties") << QStringLiteral("   ") << quint32(0x000000) << 2 << 2;
    QTest::newRow("kleur te groot") << QStringLiteral("A") << quint32(0x1000000) << 2 << 2;
    QTest::newRow("nul rijen") << QStringLiteral("A") << quint32(0x000000) << 0 << 2;
    QTest::newRow("te veel rijen") << QStringLiteral("A") << quint32(0x000000)
                                   << AutomaatOntwerp::kMaxRijen + 1 << 2;
    QTest::newRow("nul kolommen") << QStringLiteral("A") << quint32(0x000000) << 2 << 0;
    QTest::newRow("te veel kolommen") << QStringLiteral("A") << quint32(0x000000)
                                      << 2 << AutomaatOntwerp::kMaxKolommen + 1;
}

void TestAutomaatOntwerp::ongeldigeConstructorInvoerGooit()
{
    QFETCH(QString, naam);
    QFETCH(quint32, kleur);
    QFETCH(int, rijen);
    QFETCH(int, kolommen);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument,
                             AutomaatOntwerp(naam.toStdString(), Leveringssysteem::Lift,
                                             kleur, rijen, kolommen));
}

void TestAutomaatOntwerp::vakkenWordenRijPerRijGenummerd()
{
    const auto &vakken = m_ontwerp->getVakken();
    QCOMPARE(vakken.size(), std::size_t(6));
    const std::vector<std::string> verwacht{"A1", "A2", "A3", "B1", "B2", "B3"};
    for (std::size_t i = 0; i < verwacht.size(); ++i)
        QCOMPARE(vakken[i].getCode(), verwacht[i]);
}

void TestAutomaatOntwerp::codeVoorBuitenDeAutomaatGooit()
{
    QCOMPARE(AutomaatOntwerp::codeVoor(5, 5), std::string("F6"));
    QVERIFY_THROWS_EXCEPTION(std::out_of_range, AutomaatOntwerp::codeVoor(AutomaatOntwerp::kMaxRijen, 0));
    QVERIFY_THROWS_EXCEPTION(std::out_of_range, AutomaatOntwerp::codeVoor(0, -1));
}

void TestAutomaatOntwerp::onbekendVakGooit()
{
    QVERIFY(!m_ontwerp->heeftVak("Z9"));
    QVERIFY_THROWS_EXCEPTION(std::out_of_range, m_ontwerp->getVak("Z9"));
    QVERIFY_THROWS_EXCEPTION(std::out_of_range, m_ontwerp->wijzigPrijs("Z9", 100));
}

void TestAutomaatOntwerp::groterMakenBehoudtBestaandeVakken()
{
    m_ontwerp->wijzigProduct("B3", "Twix");
    m_ontwerp->wijzigPrijs("B3", 130);
    m_ontwerp->wijzigAfmetingen(4, 4);

    QCOMPARE(m_ontwerp->getVakken().size(), std::size_t(16));
    QCOMPARE(m_ontwerp->getVak("B3").getProductNaam(), std::string("Twix"));
    QCOMPARE(m_ontwerp->getVak("B3").getPrijsCent(), 130);
    QVERIFY(!m_ontwerp->getVak("D4").heeftProduct());
}

void TestAutomaatOntwerp::kleinerMakenVerwijdertVakkenBuitenDeAutomaat()
{
    m_ontwerp->wijzigProduct("B3", "Twix");
    m_ontwerp->wijzigAfmetingen(1, 1);
    QVERIFY(!m_ontwerp->heeftVak("B3"));

    // Opnieuw groter maken geeft een nieuw, leeg vak.
    m_ontwerp->wijzigAfmetingen(2, 3);
    QVERIFY(!m_ontwerp->getVak("B3").heeftProduct());
}

void TestAutomaatOntwerp::ongeldigeAfmetingenGooienEnLatenOntwerpOngewijzigd_data()
{
    QTest::addColumn<int>("rijen");
    QTest::addColumn<int>("kolommen");
    QTest::newRow("nul rijen") << 0 << 3;
    QTest::newRow("te veel rijen") << AutomaatOntwerp::kMaxRijen + 1 << 3;
    QTest::newRow("nul kolommen") << 2 << 0;
    QTest::newRow("te veel kolommen") << 2 << AutomaatOntwerp::kMaxKolommen + 1;
}

void TestAutomaatOntwerp::ongeldigeAfmetingenGooienEnLatenOntwerpOngewijzigd()
{
    QFETCH(int, rijen);
    QFETCH(int, kolommen);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_ontwerp->wijzigAfmetingen(rijen, kolommen));
    QCOMPARE(m_ontwerp->getRijen(), 2);
    QCOMPARE(m_ontwerp->getKolommen(), 3);
    QCOMPARE(m_ontwerp->getVakken().size(), std::size_t(6));
}

void TestAutomaatOntwerp::biedtStandaardAlleBetaalwijzenAan()
{
    for (Betaalwijze betaalwijze : alleBetaalwijzen)
        QVERIFY(m_ontwerp->biedtAan(betaalwijze));
}

void TestAutomaatOntwerp::betaalwijzeUitEnWeerAanZetten()
{
    m_ontwerp->zetBetaalwijze(Betaalwijze::Biljetten, false);
    QVERIFY(!m_ontwerp->biedtAan(Betaalwijze::Biljetten));
    m_ontwerp->zetBetaalwijze(Betaalwijze::Biljetten, true);
    QVERIFY(m_ontwerp->biedtAan(Betaalwijze::Biljetten));
}

void TestAutomaatOntwerp::laatsteBetaalwijzeUitzettenGooit()
{
    m_ontwerp->zetBetaalwijze(Betaalwijze::Munten, false);
    m_ontwerp->zetBetaalwijze(Betaalwijze::Biljetten, false);
    QVERIFY_THROWS_EXCEPTION(std::logic_error,
                             m_ontwerp->zetBetaalwijze(Betaalwijze::Contactloos, false));
    QVERIFY(m_ontwerp->biedtAan(Betaalwijze::Contactloos));
}

void TestAutomaatOntwerp::prijsWijzigenVanVak()
{
    m_ontwerp->wijzigPrijs("A2", 245);
    QCOMPARE(m_ontwerp->getVak("A2").getPrijsCent(), 245);
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_ontwerp->wijzigPrijs("A2", 244));
    QCOMPARE(m_ontwerp->getVak("A2").getPrijsCent(), 245);
}

void TestAutomaatOntwerp::vulAllesAanVultEnkelVakkenMetProduct()
{
    m_ontwerp->wijzigProduct("A1", "Mars");
    m_ontwerp->wijzigCapaciteit("A1", 5);
    m_ontwerp->vulAllesAan();
    QCOMPARE(m_ontwerp->getVak("A1").getVoorraad(), 5);
    QCOMPARE(m_ontwerp->getVak("A2").getVoorraad(), 0);
}

void TestAutomaatOntwerp::elkeWijzigingVerwittigtListeners()
{
    m_ontwerp->wijzigNaam("Nieuw");
    m_ontwerp->wijzigLeveringssysteem(Leveringssysteem::Lift);
    m_ontwerp->wijzigKleur(0xFFFFFF);
    m_ontwerp->wijzigAfmetingen(3, 3);
    m_ontwerp->zetBetaalwijze(Betaalwijze::Munten, false);
    m_ontwerp->zetKoffieOpties(true);
    m_ontwerp->wijzigProduct("A1", "Mars");
    m_ontwerp->wijzigPrijs("A1", 120);
    m_ontwerp->wijzigCapaciteit("A1", 6);
    m_ontwerp->wijzigVoorraad("A1", 3);
    m_ontwerp->vulAan("A1");
    m_ontwerp->vulAllesAan();
    QCOMPARE(m_teller->getAantal(), 12);
}

void TestAutomaatOntwerp::koffieOptiesEnkelBijKoffieautomaat()
{
    // UC07: melk & suiker bestaan enkel bij een koffieautomaat.
    m_ontwerp->wijzigLeveringssysteem(Leveringssysteem::Spiraal);
    m_ontwerp->zetKoffieOpties(true);
    QVERIFY(!m_ontwerp->heeftKoffieOpties());

    m_ontwerp->wijzigLeveringssysteem(Leveringssysteem::Lift);
    QVERIFY(!m_ontwerp->heeftKoffieOpties());

    m_ontwerp->wijzigLeveringssysteem(Leveringssysteem::Bereiding);
    QVERIFY(m_ontwerp->heeftKoffieOpties());

    m_ontwerp->zetKoffieOpties(false);
    QVERIFY(!m_ontwerp->heeftKoffieOpties());
}

void TestAutomaatOntwerp::ongeldigeWijzigingVerwittigtNiemand()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_ontwerp->wijzigNaam(""));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_ontwerp->wijzigPrijs("A1", 7));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_ontwerp->wijzigVoorraad("A1", 1));
    QVERIFY_THROWS_EXCEPTION(std::out_of_range, m_ontwerp->vulAan("Z9"));
    QCOMPARE(m_teller->getAantal(), 0);
}

void TestAutomaatOntwerp::dubbelAanmeldenVerwittigtMaarEenKeer()
{
    m_ontwerp->voegListenerToe(*m_teller);
    m_ontwerp->wijzigNaam("Nieuw");
    QCOMPARE(m_teller->getAantal(), 1);
}

void TestAutomaatOntwerp::afgemeldeListenerWordtNietMeerVerwittigd()
{
    m_ontwerp->verwijderListener(*m_teller);
    m_ontwerp->wijzigNaam("Nieuw");
    QCOMPARE(m_teller->getAantal(), 0);
}

void TestAutomaatOntwerp::listenerMagZichTijdensVerwittigenAfmelden()
{
    AfmeldendeListener afmelder(*m_ontwerp);
    m_ontwerp->wijzigNaam("Een");
    m_ontwerp->wijzigNaam("Twee");
    QCOMPARE(afmelder.getAantal(), 1);   // na de eerste keer afgemeld
    QCOMPARE(m_teller->getAantal(), 2);  // de andere listener krijgt alles
}

QTEST_APPLESS_MAIN(TestAutomaatOntwerp)
#include "TestAutomaatOntwerp.moc"
