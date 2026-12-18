#include "Muntbetaling.h"

#include <numeric>
#include <stdexcept>

Muntbetaling::Muntbetaling(Geldbeheer &geldbeheer)
    : m_geldbeheer(geldbeheer)
{
}

void Muntbetaling::start(int teBetalenCent)
{
    if (teBetalenCent <= 0) {
        throw std::invalid_argument("Muntbetaling: te betalen bedrag moet > 0 zijn");
    }
    if (!m_escrow.empty()) {
        throw std::logic_error("Muntbetaling: er zit nog geld in de tussenbak; "
                               "voltooi of annuleer eerst de huidige betaling");
    }
    m_teBetalenCent = teBetalenCent;
    m_bezig = true;
}

MuntControle Muntbetaling::controleer(int bedragCent) const
{
    if (!isGeldigeMunt(bedragCent)) {
        return MuntControle::OngeldigeMunt;
    }
    if (!m_bezig) {
        return MuntControle::GeenBetalingBezig;
    }
    if (isVoldaan()) {
        return MuntControle::AlBetaald;
    }

    const int overschotCent = getOntvangenCent() + bedragCent - m_teBetalenCent;
    if (overschotCent > 0) {
        // Bij voltooi() gaan eerst de ingeworpen munten naar de buisjes,
        // daarna wordt het wisselgeld genomen: simuleer dat hier.
        std::vector<int> naStorting = m_escrow;
        naStorting.push_back(bedragCent);
        if (!m_geldbeheer.kanWisselgeldGeven(overschotCent, naStorting)) {
            return MuntControle::GepastBetalen;
        }
    }
    return MuntControle::Aanvaard;
}

void Muntbetaling::ontvang(int bedragCent)
{
    if (controleer(bedragCent) != MuntControle::Aanvaard) {
        throw std::invalid_argument("Muntbetaling: munt niet aanvaard; "
                                    "controleer eerst met controleer()");
    }
    m_escrow.push_back(bedragCent);
}

int Muntbetaling::getOntvangenCent() const
{
    return std::accumulate(m_escrow.begin(), m_escrow.end(), 0);
}

bool Muntbetaling::isVoldaan() const
{
    return m_bezig && getOntvangenCent() >= m_teBetalenCent;
}

int Muntbetaling::getResterendCent() const
{
    if (!m_bezig) {
        return 0;
    }
    const int rest = m_teBetalenCent - getOntvangenCent();
    return rest > 0 ? rest : 0;
}

std::vector<int> Muntbetaling::voltooi()
{
    if (!isVoldaan()) {
        throw std::logic_error("Muntbetaling: betaling is nog niet voldaan");
    }
    const int wisselgeldCent = getOntvangenCent() - m_teBetalenCent;

    m_geldbeheer.stort(m_escrow);
    std::vector<int> wisselgeld = m_geldbeheer.geefWisselgeld(wisselgeldCent);

    reset();
    return wisselgeld;
}

std::vector<int> Muntbetaling::annuleer()
{
    std::vector<int> terug = m_escrow; // FR4: exact dezelfde munten
    reset();
    return terug;
}

bool Muntbetaling::isBezig() const
{
    return m_bezig;
}

int Muntbetaling::getTeBetalenCent() const
{
    return m_teBetalenCent;
}

bool Muntbetaling::isGeldigeMunt(int bedragCent)
{
    for (Munt munt : alleMunten) {
        if (static_cast<int>(munt) == bedragCent) {
            return true;
        }
    }
    return false;
}

void Muntbetaling::reset()
{
    m_escrow.clear();
    m_teBetalenCent = 0;
    m_bezig = false;
}
