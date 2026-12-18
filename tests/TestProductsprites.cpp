#include "Productsprites.h"

#include <QtTest>

// Unit tests voor Pixelsprite en Productsprites: elk product heeft pixel-art,
// en de vulling van een kop (koffie-animatie, UC03) loopt van leeg naar vol.
class TestProductsprites : public QObject
{
    Q_OBJECT

private slots:
    void elkProductHeeftPixelart();
    void onbekendProductKrijgtBlik();
    void vulintLeeglooptNaarVol();
    void ongeldigeRijenGooienException();
};

void TestProductsprites::elkProductHeeftPixelart()
{
    // Alle 34 producten uit de voorbeeldautomaten.
    const std::vector<std::string> producten{
        "Mars", "Twix", "Snickers", "M&M's", "Haribo", "KitKat", "Bounty", "Lion",
        "Chips paprika", "Chips zout", "Popcorn", "Tuc", "Balisto", "Leo",
        "Kinder Bueno", "Skittles", "Cola", "Cola Zero", "Fanta", "Sprite", "Ice Tea",
        "Water", "Spa Rood", "Red Bull", "Aquarius", "Minute Maid", "Fristi", "Cécémel",
        "Espresso", "Lungo", "Cappuccino", "Latte", "Chocolade", "Thee"};
    for (const std::string &naam : producten) {
        const Pixelsprite sprite = Productsprites::voorProduct(naam);
        QVERIFY2(sprite.breedte() > 0 && sprite.hoogte() > 0, naam.c_str());
        QVERIFY2(!sprite.afbeelding().isNull(), naam.c_str());
    }
}

void TestProductsprites::onbekendProductKrijgtBlik()
{
    const Pixelsprite onbekend = Productsprites::voorProduct("Onbekend");
    const Pixelsprite blik = Productsprites::voorProduct("Cola");
    QCOMPARE(onbekend.breedte(), blik.breedte());
    QCOMPARE(onbekend.hoogte(), blik.hoogte());
}

void TestProductsprites::vulintLeeglooptNaarVol()
{
    const Pixelsprite kop = Productsprites::voorProduct("Espresso");
    const QImage leeg = kop.gevuldTot(0.0);
    const QImage vol = kop.gevuldTot(1.0);

    // Leeg: geen vloeistofpixel meer over (de 'L'-kleur is weg).
    const QColor vloeistof = kop.kleur('L').value();
    QCOMPARE(leeg.pixelColor(4, 2).alpha(), 0);
    QCOMPARE(vol.pixelColor(4, 2), vloeistof);

    // Halfvol: de onderste vloeistofrijen zijn gevuld, de bovenste niet.
    const QImage half = kop.gevuldTot(0.5);
    QCOMPARE(half.pixelColor(4, 4), vloeistof);
    QCOMPARE(half.pixelColor(4, 2).alpha(), 0);
}

void TestProductsprites::ongeldigeRijenGooienException()
{
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument,
                             Pixelsprite({}, Pixelsprite::Palet{}));
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument,
                             Pixelsprite({"AB", "A"}, Pixelsprite::Palet{}));
}

QTEST_APPLESS_MAIN(TestProductsprites)
#include "TestProductsprites.moc"
