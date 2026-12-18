#include "AfmeldendeListener.h"

#include "AutomaatOntwerp.h"

AfmeldendeListener::AfmeldendeListener(AutomaatOntwerp &ontwerp)
    : m_ontwerp(ontwerp)
{
    m_ontwerp.voegListenerToe(*this);
}

void AfmeldendeListener::automaatGewijzigd()
{
    ++m_aantal;
    m_ontwerp.verwijderListener(*this);
}

int AfmeldendeListener::getAantal() const
{
    return m_aantal;
}
