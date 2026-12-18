#include "Pixelsprite.h"

#include <QPainter>
#include <QPoint>
#include <QRect>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

Pixelsprite::Pixelsprite(std::vector<std::string> rijen, Palet palet)
    : m_rijen(std::move(rijen))
    , m_palet(std::move(palet))
{
    if (m_rijen.empty() || m_rijen.front().empty())
        throw std::invalid_argument("Een sprite heeft minstens één pixel nodig.");
    for (const std::string &rij : m_rijen) {
        if (rij.size() != m_rijen.front().size())
            throw std::invalid_argument("Alle rijen van een sprite moeten even lang zijn.");
    }
    m_afbeelding = maakAfbeelding(m_rijen);
}

int Pixelsprite::breedte() const
{
    return static_cast<int>(m_rijen.front().size());
}

int Pixelsprite::hoogte() const
{
    return static_cast<int>(m_rijen.size());
}

const QImage &Pixelsprite::afbeelding() const
{
    return m_afbeelding;
}

std::optional<QColor> Pixelsprite::kleur(char teken) const
{
    const auto gevonden = m_palet.find(teken);
    if (gevonden == m_palet.end())
        return std::nullopt;
    return gevonden->second;
}

QImage Pixelsprite::gevuldTot(double fractie) const
{
    std::vector<std::size_t> vloeistofRijen;
    for (std::size_t r = 0; r < m_rijen.size(); ++r) {
        if (std::any_of(m_rijen[r].begin(), m_rijen[r].end(), isVloeistof))
            vloeistofRijen.push_back(r);
    }
    const double begrensd = std::clamp(fractie, 0.0, 1.0);
    const auto aantalVol = static_cast<std::size_t>(std::lround(begrensd * vloeistofRijen.size()));
    const std::size_t aantalLeeg = vloeistofRijen.size() - aantalVol;

    std::vector<std::string> rijen = m_rijen;
    for (std::size_t i = 0; i < aantalLeeg; ++i) { // de bovenste rijen zijn nog leeg
        for (char &teken : rijen[vloeistofRijen[i]]) {
            if (isVloeistof(teken))
                teken = 'e';
        }
    }
    return maakAfbeelding(rijen);
}

void Pixelsprite::teken(QPainter &painter, const QImage &afbeelding, const QPoint &linksboven, int schaal)
{
    painter.save();
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);
    painter.drawImage(QRect(linksboven, afbeelding.size() * schaal), afbeelding);
    painter.restore();
}

bool Pixelsprite::isVloeistof(char teken)
{
    return teken == 'L' || teken == 'M' || teken == 'F';
}

QImage Pixelsprite::maakAfbeelding(const std::vector<std::string> &rijen) const
{
    QImage beeld(breedte(), hoogte(), QImage::Format_ARGB32);
    beeld.fill(Qt::transparent);
    for (int y = 0; y < hoogte(); ++y) {
        for (int x = 0; x < breedte(); ++x) {
            if (const auto k = kleur(rijen[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)]))
                beeld.setPixelColor(x, y, *k);
        }
    }
    return beeld;
}
