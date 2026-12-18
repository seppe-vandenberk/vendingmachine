#ifndef AUTOMAATONTWERP_H
#define AUTOMAATONTWERP_H

#include "Betaalwijze.h"
#include "Leveringssysteem.h"
#include "VakOntwerp.h"

#include <cstdint>
#include <set>
#include <string>
#include <vector>

class AutomaatListener;

// Configuratie – het volledige ontwerp van één automaat, zoals de configurator
// het samenstelt: naam, kleur, leveringssysteem (UC03), betaalwijzen (UC02),
// koffie-opties (UC07) en de inhoud van alle vakken (UC08, UC09).
//
// Observer (subject): na elke geslaagde wijziging wordt elke geregistreerde
// AutomaatListener verwittigd (FR6), zodat automaat en configurator meteen
// opnieuw tekenen. Bij ongeldige invoer gooit een methode een exceptie
// (std::invalid_argument / std::logic_error / std::out_of_range), blijft het
// ontwerp ongewijzigd en wordt niemand verwittigd.
//
// Later de invoer voor de AutomaatBuilder (Team B). Geen Qt: los te testen.
class AutomaatOntwerp
{
public:
    static constexpr int kMaxRijen = 6;    // rijen A t.e.m. F
    static constexpr int kMaxKolommen = 6; // kolommen 1 t.e.m. 6
    static constexpr std::uint32_t kMaxKleur = 0xFFFFFF;

    AutomaatOntwerp(const std::string &naam, Leveringssysteem leveringssysteem,
                    std::uint32_t kleurRgb, int rijen, int kolommen);

    // Niet kopieerbaar: een kopie zou dezelfde listeners verwittigen.
    AutomaatOntwerp(const AutomaatOntwerp &) = delete;
    AutomaatOntwerp &operator=(const AutomaatOntwerp &) = delete;

    // --- Observer (niet-eigenaar: een listener meldt zich zelf weer af) ---
    void voegListenerToe(AutomaatListener &listener);
    void verwijderListener(AutomaatListener &listener);

    // --- Opvragen ---
    const std::string &getNaam() const;
    Leveringssysteem getLeveringssysteem() const;
    std::uint32_t getKleurRgb() const; // 0xRRGGBB
    int getRijen() const;
    int getKolommen() const;
    bool biedtAan(Betaalwijze betaalwijze) const;
    bool heeftKoffieOpties() const; // enkel bij Leveringssysteem::Bereiding (koffie)
    const std::vector<VakOntwerp> &getVakken() const; // rij per rij: A1, A2, ..., B1, ...
    bool heeftVak(const std::string &code) const;
    const VakOntwerp &getVak(const std::string &code) const;

    // --- Automaat wijzigen ---
    void wijzigNaam(const std::string &naam);
    void wijzigLeveringssysteem(Leveringssysteem leveringssysteem);
    void wijzigKleur(std::uint32_t kleurRgb);
    void wijzigAfmetingen(int rijen, int kolommen); // bestaande vakken behouden hun inhoud
    void zetBetaalwijze(Betaalwijze betaalwijze, bool aangeboden); // minstens één blijft over
    void zetKoffieOpties(bool aangeboden);

    // --- Vakken wijzigen ---
    void wijzigProduct(const std::string &code, const std::string &productNaam);
    void wijzigPrijs(const std::string &code, int prijsCent); // UC09
    void wijzigCapaciteit(const std::string &code, int capaciteit);
    void wijzigVoorraad(const std::string &code, int voorraad);
    void vulAan(const std::string &code); // UC08
    void vulAllesAan();                   // UC08

    // Code van het vak op een positie: (0, 0) → "A1", (1, 2) → "B3".
    static std::string codeVoor(int rij, int kolom);

private:
    VakOntwerp &vak(const std::string &code);
    void verwittig();

    std::string m_naam;
    Leveringssysteem m_leveringssysteem;
    std::uint32_t m_kleurRgb = 0;
    int m_rijen = 0;
    int m_kolommen = 0;
    std::set<Betaalwijze> m_betaalwijzen =
        std::set<Betaalwijze>(alleBetaalwijzen.begin(), alleBetaalwijzen.end());
    bool m_koffieOpties = false;
    std::vector<VakOntwerp> m_vakken;
    std::vector<AutomaatListener *> m_listeners; // niet-eigenaar
};

#endif // AUTOMAATONTWERP_H
