#ifndef PIXELSPRITE_H
#define PIXELSPRITE_H

#include <QColor>
#include <QImage>

#include <map>
#include <optional>
#include <string>
#include <vector>

class QPainter;
class QPoint;

// UI – een pixel-art-afbeelding, opgebouwd uit tekstrijen en een palet:
// elk teken is één pixel, het palet zegt welke kleur het teken heeft.
// Een teken dat niet in het palet staat, is doorzichtig.
//
// Vloeistof (tekens L, M en F) kan van onder naar boven "gevuld" worden,
// voor de koffie-animatie: wat nog niet gevuld is, wordt teken 'e' (leeg).
class Pixelsprite
{
public:
    using Palet = std::map<char, QColor>;

    // Gooit std::invalid_argument als er geen rijen zijn of ze niet even lang zijn.
    Pixelsprite(std::vector<std::string> rijen, Palet palet);

    int breedte() const;
    int hoogte() const;
    const QImage &afbeelding() const;
    std::optional<QColor> kleur(char teken) const;

    // Afbeelding met vloeistof tot 0.0 (leeg) … 1.0 (vol), gemeten in rijen.
    QImage gevuldTot(double fractie) const;

    // Tekent zonder vervaging: elke pixel wordt een vierkant van schaal × schaal.
    static void teken(QPainter &painter, const QImage &afbeelding, const QPoint &linksboven, int schaal);

private:
    static bool isVloeistof(char teken);
    QImage maakAfbeelding(const std::vector<std::string> &rijen) const;

    std::vector<std::string> m_rijen;
    Palet m_palet;
    QImage m_afbeelding;
};

#endif // PIXELSPRITE_H
