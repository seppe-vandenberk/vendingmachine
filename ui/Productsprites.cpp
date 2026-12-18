#include "Productsprites.h"

#include <QColor>

#include <array>
#include <cstdint>

namespace {

// Vormen als pixelrijen. O = contour, S = zilver, W = glans/label, D = schaduw,
// A = kleur van het product, B = kopwand, L = vloeistof, F = schuim.
const std::vector<std::string> kReep = {
    "OO........OO",
    "OAAAAAAAAAAO",
    "OAWWAAAAAAAO",
    "OAWWAAAAADAO",
    "OAAAAAAAADAO",
    "OAAAAAAAAAAO",
    "OO........OO",
};

const std::vector<std::string> kBlik = {
    "OOOOOO",
    "OSSSSO",
    "OAAAAO",
    "OAWWAO",
    "OAWWAO",
    "OAAAAO",
    "OAAAAO",
    "OAAAAO",
    "OADDAO",
    "OOOOOO",
};

const std::vector<std::string> kFles = {
    "..OO..",
    "..SS..",
    ".OAAO.",
    "OAAAAO",
    "OAWWAO",
    "OAWWAO",
    "OAAAAO",
    "OAAAAO",
    "OAAAAO",
    ".OOOO.",
};

const std::vector<std::string> kKop = {
    "OOOOOOOOO",
    "OFFFFFFFO",
    "OLLLLLLLO",
    "OLLLLLLLO",
    "OLLLLLLLO",
    "OLLLLLLLO",
    ".OBBBBBO.",
    ".OBBBBBO.",
    "..OOOOO..",
};

enum class Vorm { Reep, Blik, Fles, Kop };

struct Productbeschrijving {
    const char *naam;
    Vorm vorm;
    std::uint32_t kleurRgb;
};

// Alle producten uit de voorbeeldontwerpen (Voorbeeldontwerpen.cpp).
const std::array<Productbeschrijving, 34> kProducten{{
    // Snoep
    {"Mars", Vorm::Reep, 0x7A3B1E},
    {"Twix", Vorm::Reep, 0xD4A017},
    {"Snickers", Vorm::Reep, 0xB5651D},
    {"M&M's", Vorm::Reep, 0xE33B3B},
    {"Haribo", Vorm::Reep, 0xF5A623},
    {"KitKat", Vorm::Reep, 0xD62828},
    {"Bounty", Vorm::Reep, 0x1E3A8A},
    {"Lion", Vorm::Reep, 0xF0A500},
    {"Chips paprika", Vorm::Reep, 0xE8552C},
    {"Chips zout", Vorm::Reep, 0xF2C94C},
    {"Popcorn", Vorm::Reep, 0xFFD54A},
    {"Tuc", Vorm::Reep, 0x2E86AB},
    {"Balisto", Vorm::Reep, 0x7B4F2B},
    {"Leo", Vorm::Reep, 0x8B4513},
    {"Kinder Bueno", Vorm::Reep, 0xF4E1C1},
    {"Skittles", Vorm::Reep, 0x9B59B6},
    // Drank
    {"Cola", Vorm::Blik, 0x4A2511},
    {"Cola Zero", Vorm::Blik, 0x1A1A1A},
    {"Fanta", Vorm::Blik, 0xFF8C00},
    {"Sprite", Vorm::Blik, 0x7CC94A},
    {"Ice Tea", Vorm::Blik, 0xC68A2E},
    {"Water", Vorm::Fles, 0x7FD3FF},
    {"Spa Rood", Vorm::Fles, 0xE0523C},
    {"Red Bull", Vorm::Blik, 0x1D3C8F},
    {"Aquarius", Vorm::Blik, 0x2AA9D8},
    {"Minute Maid", Vorm::Blik, 0xF5B400},
    {"Fristi", Vorm::Blik, 0xFF6FA5},
    {"Cécémel", Vorm::Blik, 0xD35400},
    // Koffie
    {"Espresso", Vorm::Kop, 0x3E2415},
    {"Lungo", Vorm::Kop, 0x5A3620},
    {"Cappuccino", Vorm::Kop, 0xC08A5B},
    {"Latte", Vorm::Kop, 0xE0C9A6},
    {"Chocolade", Vorm::Kop, 0x5C3317},
    {"Thee", Vorm::Kop, 0xB8860B},
}};

const Productbeschrijving *zoekProduct(const std::string &naam)
{
    for (const Productbeschrijving &product : kProducten) {
        if (naam == product.naam)
            return &product;
    }
    return nullptr;
}

const std::vector<std::string> &vormRijen(Vorm vorm)
{
    switch (vorm) {
    case Vorm::Reep: return kReep;
    case Vorm::Fles: return kFles;
    case Vorm::Kop: return kKop;
    case Vorm::Blik: break;
    }
    return kBlik;
}

} // namespace

Pixelsprite Productsprites::voorProduct(const std::string &productNaam)
{
    const Productbeschrijving *beschrijving = zoekProduct(productNaam);
    const Vorm vorm = beschrijving ? beschrijving->vorm : Vorm::Blik;
    const QColor kleur = beschrijving ? QColor::fromRgb(beschrijving->kleurRgb) : QColor(0x9AA2AB);

    Pixelsprite::Palet palet{
        {'O', QColor(0x1B1B1B)},
        {'S', QColor(0xC0C7CF)},
        {'W', QColor(0xFFFFFF)},
        {'D', kleur.darker(140)},
        {'A', kleur},
        {'B', QColor(0xE8E8E8)},
        {'L', kleur},
        {'F', QColor(0xF5EFE6)},
    };
    return Pixelsprite(vormRijen(vorm), palet);
}
