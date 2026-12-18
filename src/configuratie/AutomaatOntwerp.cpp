#include "AutomaatOntwerp.h"

#include "AutomaatListener.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

AutomaatOntwerp::AutomaatOntwerp(const std::string &naam, Leveringssysteem leveringssysteem,
                                 std::uint32_t kleurRgb, int rijen, int kolommen)
    : m_leveringssysteem(leveringssysteem)
{
    // Dezelfde controles als bij een latere wijziging (er zijn nog geen listeners).
    wijzigNaam(naam);
    wijzigKleur(kleurRgb);
    wijzigAfmetingen(rijen, kolommen);
}

// ---------------------------------------------------------------------------
// Observer
// ---------------------------------------------------------------------------

void AutomaatOntwerp::voegListenerToe(AutomaatListener &listener)
{
    if (std::find(m_listeners.begin(), m_listeners.end(), &listener) == m_listeners.end())
        m_listeners.push_back(&listener);
}

void AutomaatOntwerp::verwijderListener(AutomaatListener &listener)
{
    m_listeners.erase(std::remove(m_listeners.begin(), m_listeners.end(), &listener),
                      m_listeners.end());
}

void AutomaatOntwerp::verwittig()
{
    // Over een kopie lopen: een listener mag zich tijdens het verwittigen
    // (laten) afmelden. Afgemelde listeners worden overgeslagen.
    const std::vector<AutomaatListener *> listeners = m_listeners;
    for (AutomaatListener *listener : listeners) {
        if (std::find(m_listeners.begin(), m_listeners.end(), listener) != m_listeners.end())
            listener->automaatGewijzigd();
    }
}

// ---------------------------------------------------------------------------
// Opvragen
// ---------------------------------------------------------------------------

const std::string &AutomaatOntwerp::getNaam() const
{
    return m_naam;
}

Leveringssysteem AutomaatOntwerp::getLeveringssysteem() const
{
    return m_leveringssysteem;
}

std::uint32_t AutomaatOntwerp::getKleurRgb() const
{
    return m_kleurRgb;
}

int AutomaatOntwerp::getRijen() const
{
    return m_rijen;
}

int AutomaatOntwerp::getKolommen() const
{
    return m_kolommen;
}

bool AutomaatOntwerp::biedtAan(Betaalwijze betaalwijze) const
{
    return m_betaalwijzen.count(betaalwijze) > 0;
}

bool AutomaatOntwerp::heeftKoffieOpties() const
{
    // Melk en suiker bestaan enkel bij een koffieautomaat (UC07). De keuze
    // blijft bewaard, maar telt pas als de automaat koffie bereidt.
    return m_koffieOpties && m_leveringssysteem == Leveringssysteem::Bereiding;
}

const std::vector<VakOntwerp> &AutomaatOntwerp::getVakken() const
{
    return m_vakken;
}

bool AutomaatOntwerp::heeftVak(const std::string &code) const
{
    return std::any_of(m_vakken.begin(), m_vakken.end(),
                       [&code](const VakOntwerp &vak) { return vak.getCode() == code; });
}

const VakOntwerp &AutomaatOntwerp::getVak(const std::string &code) const
{
    const auto gevonden = std::find_if(m_vakken.begin(), m_vakken.end(),
                                       [&code](const VakOntwerp &vak) { return vak.getCode() == code; });
    if (gevonden == m_vakken.end())
        throw std::out_of_range("Onbekend vak: " + code);
    return *gevonden;
}

VakOntwerp &AutomaatOntwerp::vak(const std::string &code)
{
    const auto gevonden = std::find_if(m_vakken.begin(), m_vakken.end(),
                                       [&code](const VakOntwerp &vak) { return vak.getCode() == code; });
    if (gevonden == m_vakken.end())
        throw std::out_of_range("Onbekend vak: " + code);
    return *gevonden;
}

// ---------------------------------------------------------------------------
// Automaat wijzigen
// ---------------------------------------------------------------------------

void AutomaatOntwerp::wijzigNaam(const std::string &naam)
{
    const bool leeg = std::all_of(naam.begin(), naam.end(),
                                  [](unsigned char teken) { return std::isspace(teken) != 0; });
    if (leeg)
        throw std::invalid_argument("Een automaat heeft een naam nodig.");
    m_naam = naam;
    verwittig();
}

void AutomaatOntwerp::wijzigLeveringssysteem(Leveringssysteem leveringssysteem)
{
    m_leveringssysteem = leveringssysteem;
    verwittig();
}

void AutomaatOntwerp::wijzigKleur(std::uint32_t kleurRgb)
{
    if (kleurRgb > kMaxKleur)
        throw std::invalid_argument("Een kleur is een RGB-waarde van 0x000000 tot 0xFFFFFF.");
    m_kleurRgb = kleurRgb;
    verwittig();
}

void AutomaatOntwerp::wijzigAfmetingen(int rijen, int kolommen)
{
    if (rijen < 1 || rijen > kMaxRijen || kolommen < 1 || kolommen > kMaxKolommen)
        throw std::invalid_argument("Een automaat heeft 1 tot " + std::to_string(kMaxRijen)
                                    + " rijen en 1 tot " + std::to_string(kMaxKolommen)
                                    + " kolommen.");

    // Vakken die blijven bestaan, houden hun product, prijs en voorraad.
    std::vector<VakOntwerp> nieuweVakken;
    nieuweVakken.reserve(static_cast<std::size_t>(rijen * kolommen));
    for (int rij = 0; rij < rijen; ++rij) {
        for (int kolom = 0; kolom < kolommen; ++kolom) {
            const std::string code = codeVoor(rij, kolom);
            const auto bestaand = std::find_if(m_vakken.begin(), m_vakken.end(),
                                               [&code](const VakOntwerp &vak) {
                                                   return vak.getCode() == code;
                                               });
            if (bestaand != m_vakken.end())
                nieuweVakken.push_back(*bestaand);
            else
                nieuweVakken.emplace_back(code);
        }
    }

    m_vakken = std::move(nieuweVakken);
    m_rijen = rijen;
    m_kolommen = kolommen;
    verwittig();
}

void AutomaatOntwerp::zetBetaalwijze(Betaalwijze betaalwijze, bool aangeboden)
{
    if (aangeboden) {
        m_betaalwijzen.insert(betaalwijze);
    } else {
        if (m_betaalwijzen.size() == 1 && biedtAan(betaalwijze))
            throw std::logic_error("Een automaat moet minstens één betaalwijze aanbieden.");
        m_betaalwijzen.erase(betaalwijze);
    }
    verwittig();
}

void AutomaatOntwerp::zetKoffieOpties(bool aangeboden)
{
    m_koffieOpties = aangeboden;
    verwittig();
}

// ---------------------------------------------------------------------------
// Vakken wijzigen
// ---------------------------------------------------------------------------

void AutomaatOntwerp::wijzigProduct(const std::string &code, const std::string &productNaam)
{
    vak(code).wijzigProduct(productNaam);
    verwittig();
}

void AutomaatOntwerp::wijzigPrijs(const std::string &code, int prijsCent)
{
    vak(code).wijzigPrijs(prijsCent);
    verwittig();
}

void AutomaatOntwerp::wijzigCapaciteit(const std::string &code, int capaciteit)
{
    vak(code).wijzigCapaciteit(capaciteit);
    verwittig();
}

void AutomaatOntwerp::wijzigVoorraad(const std::string &code, int voorraad)
{
    vak(code).wijzigVoorraad(voorraad);
    verwittig();
}

void AutomaatOntwerp::vulAan(const std::string &code)
{
    vak(code).vulAan();
    verwittig();
}

void AutomaatOntwerp::vulAllesAan()
{
    for (VakOntwerp &vak : m_vakken)
        vak.vulAan();
    verwittig();
}

std::string AutomaatOntwerp::codeVoor(int rij, int kolom)
{
    if (rij < 0 || rij >= kMaxRijen || kolom < 0 || kolom >= kMaxKolommen)
        throw std::out_of_range("Deze vakpositie ligt buiten de automaat.");
    return std::string(1, static_cast<char>('A' + rij)) + std::to_string(kolom + 1);
}
