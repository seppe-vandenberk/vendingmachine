#include "KoffieBereiding.h"
#include "Productuitgifte.h"
#include "TelLeveringListener.h"
#include "Uitgiftevak.h"
#include "Vak.h"

#include <QtTest>

#include <memory>
#include <stdexcept>

// Unit tests voor KoffieBereiding (UC03, UC07, UC08, FR1, FR3, UC11).
class TestKoffieBereiding : public QObject
{
    Q_OBJECT

private slots:
    void init();

    // UC03 / UC07 – koffiebereiding met supplementen
    void bereidtKoffieMetMelkEnSuikerEnVerbruiktIngredienten();
    void bereidtCappuccinoMetJuisteNaamEnZonderSupplementBug();

    // FR1 / FR3 – foutgevallen
    void weigertAlsIngredientOpIsEnSpaartVoorraad();
    void weigertBijDefecteZetgroep();
    void weigertAlsUitgiftevakVolIs();

    // UC08 – ingrediënten bijvullen & validatie
    void vulEnVoegIngredientenToe();
    void negatieveIngredientenGooien();

private:
    std::unique_ptr<KoffieBereiding> m_bereiding;
    std::unique_ptr<TelLeveringListener> m_listener;
    std::unique_ptr<Uitgiftevak> m_uitgiftevak;
};

void TestKoffieBereiding::init()
{
    m_bereiding = std::make_unique<KoffieBereiding>();
    m_listener = std::make_unique<TelLeveringListener>();
    m_uitgiftevak = std::make_unique<Uitgiftevak>();
    m_bereiding->setListener(m_listener.get());
    m_bereiding->koppelUitgiftevak(m_uitgiftevak.get());
}

void TestKoffieBereiding::bereidtKoffieMetMelkEnSuikerEnVerbruiktIngredienten()
{
    Productuitgifte &uitgifte = *m_bereiding;
    Vak vak("C1", "Espresso");
    vak.voegProductToe("Espresso");

    m_bereiding->setOpties(KoffieOpties(1, 2));
    QVERIFY(uitgifte.kanLeveren(vak));
    QVERIFY(uitgifte.lever(vak));

    QVERIFY(!vak.heeftVoorraad());
    QCOMPARE(m_bereiding->getLaatsteFout(), LeveringFout::GeenFout);
    QCOMPARE(m_bereiding->getLaatstGeleverdProduct(), std::string("Espresso (melk: 1, suiker: 2)"));
    QCOMPARE(m_uitgiftevak->getProductNaam(), std::string("Espresso (melk: 1, suiker: 2)"));
    QCOMPARE(m_listener->getAantalGeleverd(), 1);
    QCOMPARE(m_listener->getLaatsteProductNaam(), std::string("Espresso (melk: 1, suiker: 2)"));

    QCOMPARE(m_bereiding->getWaterMl(), 1000 - KoffieBereiding::kBasisWaterMl);
    QCOMPARE(m_bereiding->getBonenGram(), 100 - KoffieBereiding::kBasisBonenGram);
    QCOMPARE(m_bereiding->getMelkMl(), 500 - KoffieBereiding::kMelkPerNiveauMl);
    QCOMPARE(m_bereiding->getSuikerGram(), 250 - 2 * KoffieBereiding::kSuikerPerNiveauGram);
}

void TestKoffieBereiding::bereidtCappuccinoMetJuisteNaamEnZonderSupplementBug()
{
    Vak vak("C2", "Cappuccino");
    vak.voegProductToe("Cappuccino");

    m_bereiding->setOpties(KoffieOpties(0, 0));
    QVERIFY(m_bereiding->lever(vak));
    QCOMPARE(m_bereiding->getLaatstGeleverdProduct(), std::string("Cappuccino"));
}

void TestKoffieBereiding::weigertAlsIngredientOpIsEnSpaartVoorraad()
{
    Vak vak("C1", "Espresso");
    vak.voegProductToe("Espresso");

    m_bereiding->vulIngredienten(200, 8, 0, 0);
    m_bereiding->setOpties(KoffieOpties(1, 0));

    QVERIFY(!m_bereiding->kanLeveren(vak));
    QVERIFY(!m_bereiding->lever(vak));
    QCOMPARE(m_bereiding->getLaatsteFout(), LeveringFout::IngredientOp);
    QCOMPARE(m_listener->getAantalMislukt(), 1);
    QCOMPARE(m_listener->getLaatsteFout(), LeveringFout::IngredientOp);
    QVERIFY(vak.heeftVoorraad());
    QCOMPARE(m_bereiding->getWaterMl(), 200);
}

void TestKoffieBereiding::weigertBijDefecteZetgroep()
{
    Vak vak("C1", "Espresso");
    vak.voegProductToe("Espresso");

    m_bereiding->setZetgroepDefect(true);
    QVERIFY(m_bereiding->isZetgroepDefect());
    QVERIFY(!m_bereiding->kanLeveren(vak));
    QVERIFY(!m_bereiding->lever(vak));
    QCOMPARE(m_bereiding->getLaatsteFout(), LeveringFout::BereidingMislukt);
    QCOMPARE(m_listener->getAantalMislukt(), 1);
    QVERIFY(vak.heeftVoorraad());
}

void TestKoffieBereiding::weigertAlsUitgiftevakVolIs()
{
    Vak vak("C1", "Espresso");
    vak.voegProductToe("Espresso #1");
    vak.voegProductToe("Espresso #2");

    QVERIFY(m_bereiding->lever(vak));
    QVERIFY(!m_bereiding->kanLeveren(vak));
    QVERIFY(!m_bereiding->lever(vak));
    QCOMPARE(m_bereiding->getLaatsteFout(), LeveringFout::UitgiftevakVol);
    QCOMPARE(vak.voorraadAantal(), 1);
}

void TestKoffieBereiding::vulEnVoegIngredientenToe()
{
    m_bereiding->vulIngredienten(100, 10, 20, 5);
    m_bereiding->voegIngredientenToe(300, 15, 30, 10);
    QCOMPARE(m_bereiding->getWaterMl(), 400);
    QCOMPARE(m_bereiding->getBonenGram(), 25);
    QCOMPARE(m_bereiding->getMelkMl(), 50);
    QCOMPARE(m_bereiding->getSuikerGram(), 15);
}

void TestKoffieBereiding::negatieveIngredientenGooien()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_bereiding->vulIngredienten(-1, 0, 0, 0));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument,
                             m_bereiding->voegIngredientenToe(0, -1, 0, 0));
}

QTEST_APPLESS_MAIN(TestKoffieBereiding)
#include "TestKoffieBereiding.moc"
