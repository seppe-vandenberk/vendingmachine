#include "AbstracteBetaling.h"

#include <algorithm>
#include <stdexcept>

void AbstracteBetaling::start(int teBetalenCent)
{
    if (teBetalenCent <= 0) {
        throw std::invalid_argument("Betaling: te betalen bedrag moet > 0 zijn");
    }
    if (m_bezig) {
        throw std::logic_error("Betaling: er is al een betaling bezig; "
                               "voltooi of annuleer die eerst");
    }
    m_teBetalenCent = teBetalenCent;
    m_bezig = true;
}

bool AbstracteBetaling::isVoldaan() const
{
    return m_bezig && getOntvangenCent() >= m_teBetalenCent;
}

int AbstracteBetaling::getResterendCent() const
{
    if (!m_bezig) {
        return 0;
    }
    const int rest = m_teBetalenCent - getOntvangenCent();
    return rest > 0 ? rest : 0;
}

bool AbstracteBetaling::isBezig() const
{
    return m_bezig;
}

int AbstracteBetaling::getTeBetalenCent() const
{
    return m_teBetalenCent;
}

void AbstracteBetaling::beeindig()
{
    m_teBetalenCent = 0;
    m_bezig = false;
}

void AbstracteBetaling::voegListenerToe(BetalingListener &listener)
{
    if (std::find(m_listeners.begin(), m_listeners.end(), &listener) == m_listeners.end()) {
        m_listeners.push_back(&listener);
    }
}

void AbstracteBetaling::verwijderListener(BetalingListener &listener)
{
    m_listeners.erase(std::remove(m_listeners.begin(), m_listeners.end(), &listener),
                      m_listeners.end());
}

void AbstracteBetaling::meldOntvangen(int bedragCent) const
{
    for (BetalingListener *listener : m_listeners) {
        listener->bedragOntvangen(getBetaalwijze(), bedragCent);
    }
}

void AbstracteBetaling::meldVoltooid() const
{
    for (BetalingListener *listener : m_listeners) {
        listener->betalingVoltooid(getBetaalwijze());
    }
}
