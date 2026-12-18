#include "NepGeluidSpeler.h"

#include "Deuntje.h"

void NepGeluidSpeler::speel(const Deuntje &deuntje)
{
    m_gespeeld.push_back(deuntje.getNaam());
}

const std::vector<std::string> &NepGeluidSpeler::getGespeeld() const
{
    return m_gespeeld;
}
