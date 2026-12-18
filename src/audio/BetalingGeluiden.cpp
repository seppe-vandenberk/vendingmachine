#include "BetalingGeluiden.h"

#include "AkkoordDeuntje.h"
#include "BiljetDeuntje.h"
#include "MuntDeuntje.h"
#include "SuccesDeuntje.h"

BetalingGeluiden::BetalingGeluiden(GeluidSpeler &speler)
    : m_speler(speler)
    , m_succesDeuntje(std::make_unique<SuccesDeuntje>())
{
    m_ontvangstDeuntjes[Betaalwijze::Munten] = std::make_unique<MuntDeuntje>();
    m_ontvangstDeuntjes[Betaalwijze::Biljetten] = std::make_unique<BiljetDeuntje>();
    m_ontvangstDeuntjes[Betaalwijze::Contactloos] = std::make_unique<AkkoordDeuntje>();
}

void BetalingGeluiden::bedragOntvangen(Betaalwijze wijze, int /*bedragCent*/)
{
    m_speler.speel(*m_ontvangstDeuntjes.at(wijze));
}

void BetalingGeluiden::betalingVoltooid(Betaalwijze /*wijze*/)
{
    m_speler.speel(*m_succesDeuntje);
}
