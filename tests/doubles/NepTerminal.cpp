#include "NepTerminal.h"

void NepTerminal::setAntwoord(TerminalAntwoord antwoord)
{
    m_antwoord = antwoord;
}

TerminalAntwoord NepTerminal::autoriseer(int bedragCent)
{
    ++m_aantalAutorisaties;
    m_laatsteBedragCent = bedragCent;
    return m_antwoord;
}

void NepTerminal::bevestig()
{
    ++m_aantalBevestigingen;
}

void NepTerminal::annuleer()
{
    ++m_aantalAnnulaties;
}

int NepTerminal::getAantalAutorisaties() const
{
    return m_aantalAutorisaties;
}

int NepTerminal::getAantalBevestigingen() const
{
    return m_aantalBevestigingen;
}

int NepTerminal::getAantalAnnulaties() const
{
    return m_aantalAnnulaties;
}

int NepTerminal::getLaatsteBedragCent() const
{
    return m_laatsteBedragCent;
}
