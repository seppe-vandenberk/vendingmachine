#include "SimulatieTerminal.h"

#include <stdexcept>

void SimulatieTerminal::setVolgendAntwoord(TerminalAntwoord antwoord)
{
    m_volgendAntwoord = antwoord;
}

TerminalAntwoord SimulatieTerminal::autoriseer(int bedragCent)
{
    if (bedragCent <= 0) {
        throw std::invalid_argument("SimulatieTerminal: bedrag moet > 0 zijn");
    }
    const TerminalAntwoord antwoord = m_volgendAntwoord;
    m_volgendAntwoord = TerminalAntwoord::Goedgekeurd;
    m_reservering = (antwoord == TerminalAntwoord::Goedgekeurd);
    return antwoord;
}

void SimulatieTerminal::bevestig()
{
    m_reservering = false;
}

void SimulatieTerminal::annuleer()
{
    m_reservering = false;
}

bool SimulatieTerminal::heeftReservering() const
{
    return m_reservering;
}
