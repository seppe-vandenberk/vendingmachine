#include "KoffieBereiding.h"
#include "KoffieOpties.h"
#include "Uitgiftevak.h"
#include "Vak.h"

#include <QSignalSpy>
#include <QtTest>

#include <deque>

class TestVak : public Vak
{
public:
    explicit TestVak(const QString &code, const QString &naam)
        : m_code(code)
        , m_naam(naam)
    {
    }

    bool heeftVoorraad() const override
    {
        return !m_producten.empty();
    }

    QString getCode() const override
    {
        return m_code;
    }

    QString getProductNaam() const override
    {
        return m_naam;
    }

    QString neemVolgendProduct() override
    {
        if (m_producten.empty()) {
            return QString();
        }
        const QString product = m_producten.front();
        m_producten.pop_front();
        return product;
    }

    void vul()
    {
        m_producten.push_back(m_naam);
    }

private:
    QString m_code;
    QString m_naam;
    std::deque<QString> m_producten;
};

class TestKoffieUitgiftevak : public QObject
{
    Q_OBJECT

private slots:
    void uitgiftevakPlaatsenEnUitnemen();
    void uitgiftevakWeigertVolVak();
    void koffieOptiesMeerprijs();
    void koffieBereidingMetMelkEnSuiker();
    void ingredientOp();
    void bereidingMislukt();

private:
    void vulVak(TestVak &vak)
    {
        vak.vul();
    }
};

void TestKoffieUitgiftevak::uitgiftevakPlaatsenEnUitnemen()
{
    Uitgiftevak vak;
    QSignalSpy statusSpy(&vak, &Uitgiftevak::vakStatusGewijzigd);
    QSignalSpy volSpy(&vak, &Uitgiftevak::volStatusGewijzigd);

    QVERIFY(vak.plaatsProduct("C1", "Latte"));
    QVERIFY(vak.bevatProduct());
    QCOMPARE(vak.getVakCode(), QString("C1"));
    QCOMPARE(vak.getProductNaam(), QString("Latte"));
    QCOMPARE(statusSpy.count(), 1);
    QCOMPARE(volSpy.count(), 1);

    QCOMPARE(vak.neemUit(), QString("Latte"));
    QVERIFY(!vak.bevatProduct());
    QCOMPARE(statusSpy.count(), 2);
    QCOMPARE(volSpy.count(), 2);
}

void TestKoffieUitgiftevak::uitgiftevakWeigertVolVak()
{
    Uitgiftevak vak;
    QVERIFY(vak.plaatsProduct("C1", "Latte"));
    QVERIFY(!vak.plaatsProduct("C2", "Espresso"));
    QCOMPARE(vak.getProductNaam(), QString("Latte"));
}

void TestKoffieUitgiftevak::koffieOptiesMeerprijs()
{
    KoffieOpties opties(1, 2);
    QCOMPARE(opties.getMelkNiveau(), 1);
    QCOMPARE(opties.getSuikerNiveau(), 2);
    QCOMPARE(opties.berekenMeerprijsCent(), 75);
    QCOMPARE(opties.omschrijving(), QString("Espresso (melk: 1, suiker: 2)"));
}

void TestKoffieUitgiftevak::koffieBereidingMetMelkEnSuiker()
{
    TestVak vak("C1", "Espresso");
    vulVak(vak);

    KoffieBereiding bereiding;
    bereiding.setOpties(KoffieOpties(1, 2));
    QSignalSpy koffieSpy(&bereiding, &KoffieBereiding::koffieBereid);
    QSignalSpy leveringSpy(&bereiding, &KoffieBereiding::productGeleverd);

    QVERIFY(bereiding.kanLeveren(vak));
    QVERIFY(bereiding.lever(vak));
    QVERIFY(!vak.heeftVoorraad());
    QCOMPARE(koffieSpy.count(), 1);
    QCOMPARE(leveringSpy.count(), 1);
}

void TestKoffieUitgiftevak::ingredientOp()
{
    TestVak vak("C1", "Espresso");
    vulVak(vak);

    KoffieBereiding bereiding;
    bereiding.vulIngredienten(200, 8, 0, 0);
    bereiding.setOpties(KoffieOpties(1, 0));
    QSignalSpy foutSpy(&bereiding, &KoffieBereiding::leveringMislukt);

    QVERIFY(!bereiding.kanLeveren(vak));
    QVERIFY(!bereiding.lever(vak));
    QCOMPARE(foutSpy.count(), 1);
    QVERIFY(vak.heeftVoorraad());
}

void TestKoffieUitgiftevak::bereidingMislukt()
{
    TestVak vak("C1", "Espresso");
    vulVak(vak);

    KoffieBereiding bereiding;
    bereiding.setZetgroepDefect(true);
    QSignalSpy foutSpy(&bereiding, &KoffieBereiding::leveringMislukt);

    QVERIFY(!bereiding.kanLeveren(vak));
    QVERIFY(!bereiding.lever(vak));
    QCOMPARE(foutSpy.count(), 1);
    QVERIFY(vak.heeftVoorraad());
}

QTEST_APPLESS_MAIN(TestKoffieUitgiftevak)

#include "test_koffie_uitgiftevak.moc"
