#include "ContanteBetaling.h"

#include <numeric>
#include <stdexcept>

ContanteBetaling::ContanteBetaling(Geldbeheer &geldbeheer)
    : m_geldbeheer(geldbeheer)
{
}

BetalingControle ContanteBetaling::controleer(int bedragCent) const
{
    if (!isGeldigeCoupure(bedragCent)) {
        return BetalingControle::OngeldigBedrag;
    }
    if (!isBezig()) {
        return BetalingControle::GeenBetalingBezig;
    }
    if (isVoldaan()) {
        return BetalingControle::AlBetaald;
    }

    const int overschotCent = getOntvangenCent() + bedragCent - getTeBetalenCent();
    if (overschotCent > 0) {
        // Bij voltooi() gaat eerst het ingeworpen geld naar Geldbeheer,
        // daarna wordt het wisselgeld genomen: simuleer dat hier.
        std::vector<int> naStorting = m_escrow;
        naStorting.push_back(bedragCent);
        if (!m_geldbeheer.kanWisselgeldGeven(overschotCent, naStorting)) {
            return BetalingControle::GepastBetalen;
        }
    }
    return BetalingControle::Aanvaard;
}

void ContanteBetaling::ontvang(int bedragCent)
{
    if (controleer(bedragCent) != BetalingControle::Aanvaard) {
        throw std::invalid_argument("ContanteBetaling: bedrag niet aanvaard; "
                                    "controleer eerst met controleer()");
    }
    m_escrow.push_back(bedragCent);
    meldOntvangen(bedragCent);
}

int ContanteBetaling::getOntvangenCent() const
{
    return std::accumulate(m_escrow.begin(), m_escrow.end(), 0);
}

std::vector<int> ContanteBetaling::voltooi()
{
    if (!isVoldaan()) {
        throw std::logic_error("ContanteBetaling: betaling is nog niet voldaan");
    }
    const int wisselgeldCent = getOntvangenCent() - getTeBetalenCent();

    m_geldbeheer.stort(m_escrow);
    std::vector<int> wisselgeld = m_geldbeheer.geefWisselgeld(wisselgeldCent);

    m_escrow.clear();
    beeindig();
    meldVoltooid();
    return wisselgeld;
}

std::vector<int> ContanteBetaling::annuleer()
{
    std::vector<int> terug;
    terug.swap(m_escrow); // FR4: exact hetzelfde geld
    beeindig();
    return terug;
}
