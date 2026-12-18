#include "ContactlozeBetaling.h"

#include <stdexcept>

ContactlozeBetaling::ContactlozeBetaling(BetaalTerminal &terminal)
    : m_terminal(terminal)
{
}

BetalingControle ContactlozeBetaling::controleer(int bedragCent) const
{
    if (!isBezig()) {
        return BetalingControle::GeenBetalingBezig;
    }
    if (isVoldaan()) {
        return BetalingControle::AlBetaald;
    }
    if (bedragCent != getTeBetalenCent()) {
        return BetalingControle::OngeldigBedrag; // contactloos: exact bedrag
    }
    return BetalingControle::Aanvaard;
}

void ContactlozeBetaling::ontvang(int bedragCent)
{
    if (controleer(bedragCent) != BetalingControle::Aanvaard) {
        throw std::invalid_argument("ContactlozeBetaling: bedrag niet aanvaard; "
                                    "controleer eerst met controleer()");
    }
    m_laatsteAntwoord = m_terminal.autoriseer(bedragCent);
    if (m_laatsteAntwoord == TerminalAntwoord::Goedgekeurd) {
        m_ontvangenCent = bedragCent;
        meldOntvangen(bedragCent);
    }
}

int ContactlozeBetaling::getOntvangenCent() const
{
    return m_ontvangenCent;
}

std::vector<int> ContactlozeBetaling::voltooi()
{
    if (!isVoldaan()) {
        throw std::logic_error("ContactlozeBetaling: betaling is nog niet voldaan");
    }
    m_terminal.bevestig();
    reset();
    meldVoltooid();
    return {};
}

std::vector<int> ContactlozeBetaling::annuleer()
{
    if (m_ontvangenCent > 0) {
        m_terminal.annuleer(); // reservering vrijgeven
    }
    reset();
    return {};
}

Betaalwijze ContactlozeBetaling::getBetaalwijze() const
{
    return Betaalwijze::Contactloos;
}

std::optional<TerminalAntwoord> ContactlozeBetaling::getLaatsteAntwoord() const
{
    return m_laatsteAntwoord;
}

void ContactlozeBetaling::reset()
{
    m_ontvangenCent = 0;
    m_laatsteAntwoord.reset();
    beeindig();
}
