#include "Wisselgeld.h"

#include <QtTest>

#include <stdexcept>

// Unit tests voor Wisselgeld (UC04).
class TestWisselgeld : public QObject
{
    Q_OBJECT

private slots:
    void nulBedragGeeftGeenMunten();
    void negatiefBedragGooit();
    void kiestMinsteAantalMunten();
    void vermijdtGreedyVal();
    void houdtRekeningMetAantalPerBuisje();
    void onmogelijkBedragGeeftGeenOplossing();
    void legeBuisjesGevenGeenOplossing();

private:
    Wisselgeld m_wisselgeld;
};

using Munten = std::vector<int>;

void TestWisselgeld::nulBedragGeeftGeenMunten()
{
    const auto resultaat = m_wisselgeld.bereken(0, {{50, 1}});
    QVERIFY(resultaat.has_value());
    QVERIFY(resultaat->empty());
}

void TestWisselgeld::negatiefBedragGooit()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, m_wisselgeld.bereken(-5, {{5, 1}}));
}

void TestWisselgeld::kiestMinsteAantalMunten()
{
    const auto resultaat = m_wisselgeld.bereken(80, {{10, 10}, {20, 10}, {50, 10}});
    QVERIFY(resultaat.has_value());
    QCOMPARE(*resultaat, (Munten{50, 20, 10}));
}

void TestWisselgeld::vermijdtGreedyVal()
{
    // 60c met 1×50c en 3×20c: greedy kiest 50c en loopt vast.
    const auto resultaat = m_wisselgeld.bereken(60, {{50, 1}, {20, 3}});
    QVERIFY(resultaat.has_value());
    QCOMPARE(*resultaat, (Munten{20, 20, 20}));
}

void TestWisselgeld::houdtRekeningMetAantalPerBuisje()
{
    const auto resultaat = m_wisselgeld.bereken(40, {{20, 1}, {10, 4}});
    QVERIFY(resultaat.has_value());
    QCOMPARE(*resultaat, (Munten{20, 10, 10}));
}

void TestWisselgeld::onmogelijkBedragGeeftGeenOplossing()
{
    QVERIFY(!m_wisselgeld.bereken(30, {{20, 5}}).has_value());
}

void TestWisselgeld::legeBuisjesGevenGeenOplossing()
{
    QVERIFY(!m_wisselgeld.bereken(50, {{50, 0}, {20, 0}}).has_value());
}

QTEST_APPLESS_MAIN(TestWisselgeld)
#include "TestWisselgeld.moc"
