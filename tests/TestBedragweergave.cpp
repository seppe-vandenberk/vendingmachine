#include "Bedragweergave.h"

#include <QtTest>

// Unit tests voor Bedragweergave: de notatie van bedragen in de UI
// (UC02 betalen, UC09 prijzen aanpassen).
class TestBedragweergave : public QObject
{
    Q_OBJECT

private slots:
    void alsTekstToontEuroMetKomma_data();
    void alsTekstToontEuroMetKomma();
    void leesCentAanvaardtGangbareNotaties_data();
    void leesCentAanvaardtGangbareNotaties();
    void leesCentWeigertOngeldigeInvoer_data();
    void leesCentWeigertOngeldigeInvoer();
};

void TestBedragweergave::alsTekstToontEuroMetKomma_data()
{
    QTest::addColumn<int>("cent");
    QTest::addColumn<QString>("tekst");
    QTest::newRow("nul") << 0 << QStringLiteral("€ 0,00");
    QTest::newRow("vijf cent") << 5 << QStringLiteral("€ 0,05");
    QTest::newRow("euro vijftig") << 150 << QStringLiteral("€ 1,50");
    QTest::newRow("honderd euro") << 10000 << QStringLiteral("€ 100,00");
    QTest::newRow("negatief") << -150 << QStringLiteral("€ -1,50");
}

void TestBedragweergave::alsTekstToontEuroMetKomma()
{
    QFETCH(int, cent);
    QFETCH(QString, tekst);
    QCOMPARE(Bedragweergave::alsTekst(cent), tekst);
}

void TestBedragweergave::leesCentAanvaardtGangbareNotaties_data()
{
    QTest::addColumn<QString>("tekst");
    QTest::addColumn<int>("cent");
    QTest::newRow("komma") << QStringLiteral("1,50") << 150;
    QTest::newRow("punt") << QStringLiteral("1.50") << 150;
    QTest::newRow("één decimaal") << QStringLiteral("1,5") << 150;
    QTest::newRow("geheel getal") << QStringLiteral("2") << 200;
    QTest::newRow("met euroteken") << QStringLiteral("€ 2,05") << 205;
    QTest::newRow("euroteken zonder spatie") << QStringLiteral("€2") << 200;
    QTest::newRow("spaties rond") << QStringLiteral("  0,05 ") << 5;
    QTest::newRow("eigen notatie terug inlezen") << Bedragweergave::alsTekst(1995) << 1995;
}

void TestBedragweergave::leesCentAanvaardtGangbareNotaties()
{
    QFETCH(QString, tekst);
    QFETCH(int, cent);
    const std::optional<int> gelezen = Bedragweergave::leesCent(tekst);
    QVERIFY(gelezen.has_value());
    QCOMPARE(*gelezen, cent);
}

void TestBedragweergave::leesCentWeigertOngeldigeInvoer_data()
{
    QTest::addColumn<QString>("tekst");
    QTest::newRow("leeg") << QString();
    QTest::newRow("tekst") << QStringLiteral("abc");
    QTest::newRow("negatief") << QStringLiteral("-1");
    QTest::newRow("drie decimalen") << QStringLiteral("1,234");
    QTest::newRow("twee komma's") << QStringLiteral("1,2,3");
    QTest::newRow("enkel komma") << QStringLiteral(",50");
    QTest::newRow("niet-westers cijfer") << QStringLiteral("١");
}

void TestBedragweergave::leesCentWeigertOngeldigeInvoer()
{
    QFETCH(QString, tekst);
    QVERIFY(!Bedragweergave::leesCent(tekst).has_value());
}

QTEST_APPLESS_MAIN(TestBedragweergave)
#include "TestBedragweergave.moc"
