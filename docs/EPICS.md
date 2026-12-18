# Vending Machine – Epics & Takenlijst

Dit document vertaalt de use cases (**UC01–UC11**) naar Epics en concrete taken voor het **Qt 6 Widgets / C++17 (OOP)** project.

## Overzicht Use Case → Epic Mapping

| Use Case | Titel | Epic |
| :--- | :--- | :--- |
| **UC01** | Product selecteren | [Epic 2](#epic-2-productselectie--koffie-opties-uc01-uc07) |
| **UC02** | Betalen | [Epic 3](#epic-3-betaling-wisselgeld--annulatie-uc02-uc04-uc05-uc06) |
| **UC03** | Product ontvangen | [Epic 4](#epic-4-productuitgifte-per-automaattype-uc03) |
| **UC04** | Wisselgeld ontvangen | [Epic 3](#epic-3-betaling-wisselgeld--annulatie-uc02-uc04-uc05-uc06) |
| **UC05** | Aankoop annuleren | [Epic 3](#epic-3-betaling-wisselgeld--annulatie-uc02-uc04-uc05-uc06) |
| **UC06** | Klant te weinig geld | [Epic 3](#epic-3-betaling-wisselgeld--annulatie-uc02-uc04-uc05-uc06) |
| **UC07** | Melk & suiker bij de koffie | [Epic 2](#epic-2-productselectie--koffie-opties-uc01-uc07) |
| **UC08** | Voorraad aanvullen (FIFO queue) | [Epic 5](#epic-5-beheer-voorraad-prijzen--geldbeheer-uc08-uc09-uc10) |
| **UC09** | Prijzen aanpassen | [Epic 5](#epic-5-beheer-voorraad-prijzen--geldbeheer-uc08-uc09-uc10) |
| **UC10** | Geldbeheer | [Epic 5](#epic-5-beheer-voorraad-prijzen--geldbeheer-uc08-uc09-uc10) |
| **UC11** | Foutcodes uitlezen | [Epic 6](#epic-6-logging-foutcodes--technische-diagnose-uc11) |

---

## Epic 1: Domeinarchitectuur & Basisstructuur (OOP / Qt)

Opzetten van een zuivere objectgeoriënteerde C++17-architectuur die de domeinlogica strikt scheidt van de Qt Widgets UI, met ondersteuning voor verschillende automaattypes en betrouwbare geldberekening in centen.

### C++ Domeinlogica
- [ ] Domeinmappen en CMake-targets structureren (bv. `src/domain`, `src/ui`, `tests`) in `CMakeLists.txt`
- [ ] Basisklassen ontwerpen: `Product` (id, naam, basisprijs in centen) en `Slot` / `Vak` (code zoals `A1`, prijs, capaciteit, FIFO-wachtrij)
- [ ] Abstracte basisklasse `VendingMachine` definiëren met gemeenschappelijke state (geselecteerd vak, ingeworpen saldo, transactiestatus)
- [ ] Afgeleide automaatklassen uitwerken: `CandyMachine` (snoepautomaat), `DrinkMachine` (drankautomaat) en `CoffeeMachine` (koffieautomaat)
- [ ] Geldrepresentatie standaardiseren in gehele centen (`int` / `Money`-hulpfuncties voor weergave als `€ X,XX`) om afrondingsfouten te vermijden

### Qt Widgets UI
- [ ] Hoofdvenster (`MainWindow`) indelen met navigatie/tabs voor **Klantweergave**, **Bijvuller/Beheer** en **Technieker (Logs)**
- [ ] Mogelijkheid voorzien om het actieve automaattype (Snoep / Drank / Koffie) te kiezen of tussen instanties te schakelen

### Foutafhandeling & Tests
- [ ] Unit testframework integreren in `CMakeLists.txt` (bv. `Qt6::Test` of Catch2/GoogleTest)
- [ ] Basistests schrijven voor geldberekening en aanmaak van de drie automaattypes

---

## Epic 2: Productselectie & Koffie-opties (`UC01`, `UC07`)

De klant kan een product kiezen via een vakcode (bijv. `A1`) of touchscreen, de prijs bekijken en bij een koffieautomaat supplementen (melk, suiker) selecteren.

### C++ Domeinlogica
- [ ] Productselectie implementeren op `VendingMachine` (`selectSlot(code)`), inclusief opzoeken van vakprijs en beschikbaarheid (`UC01`)
- [ ] Supplementenmodel uitwerken (`Supplement` / `CoffeeOptions` met o.a. melk en suiker, optionele meerprijs en hoeveelheidsniveaus) (`UC07`)
- [ ] Prijsberekening in `CoffeeMachine` uitbreiden zodat geselecteerde supplementen worden meegenomen in het totaalbedrag (`UC01`, `UC07`)

### Qt Widgets UI
- [ ] Touchscreen productgrid bouwen met knoppen per vak (code, productnaam, prijs, voorraadstatus) (`UC01`)
- [ ] Keypad / code-invoerveld toevoegen zodat een klant een code zoals `A1` manueel kan intypen en bevestigen (`UC01`)
- [ ] Informatiedisplay tonen met geselecteerd product, totaalprijs en duidelijke statusmelding (`UC01`)
- [ ] Supplementen-keuzescherm of -paneel tonen bij selectie in de koffieautomaat (keuze voor melk en suiker) (`UC07`)

### Foutafhandeling & Tests
- [ ] Foutafhandeling voor ongeldige/onbestaande vakcode (bijv. `Z9`) en uitverkocht vak (`UC01`)
- [ ] Unit tests voor productselectie via code en totaalprijsberekening met/zonder melk en suiker (`UC01`, `UC07`)

---

## Epic 3: Betaling, Wisselgeld & Annulatie (`UC02`, `UC04`, `UC05`, `UC06`)

De klant kan betalen met munten, briefgeld of contactloos (Bancontact/smartphone), krijgt wisselgeld terug bij overbetaling, kan annuleren vóór uitgifte en krijgt correcte feedback bij onvoldoende saldo.

### C++ Domeinlogica
- [ ] Betalingsmodel implementeren met ondersteuning voor contant geld (munten & briefgeld per coupure) en contactloos (Bancontact/smartphone) (`UC02`)
- [ ] Transactiebeheer bijhouden: verschuldigd bedrag, reeds ingeworpen geld per coupure en resterend bedrag (`UC02`, `UC06`)
- [ ] Validatie bij betalingspoging / uitgifte wanneer het ingeworpen of beschikbare saldo ontoereikend is (`UC06`)
- [ ] Wisselgeldalgoritme implementeren dat het teveel betaalde bedrag teruggeeft op basis van de aanwezige wisselgeldbuisjes (`UC04`)
- [ ] Annulatielogica implementeren vóór productuitgifte: transactie resetten en exact het ingeworpen geld teruggeven (`UC05`)

### Qt Widgets UI
- [ ] Betaalpaneel ontwerpen met knoppen voor muntstukken (`€0,05` t.e.m. `€2,00`), briefgeld (`€5`, `€10`, `€20`) en contactloos betalen (`UC02`)
- [ ] Live saldo-overzicht tonen: te betalen bedrag, betaald bedrag en nog te betalen / teveel betaald (`UC02`, `UC06`)
- [ ] Duidelijke melding tonen bij onvoldoende geld (`UC06`) met optie om extra geld in te werpen of te annuleren
- [ ] Annuleerknop toevoegen die vóór uitgifte actief is en het teruggegeven geld overzichtelijk toont (`UC05`)
- [ ] Wisselgeldvak/overzicht tonen met de exact teruggegeven munten en briefjes (`UC04`)

### Foutafhandeling & Tests
- [ ] Edge case afhandelen: geen of onvoldoende wisselgeld beschikbaar in de wisselgeldbuisjes (`UC04`)
- [ ] Edge case afhandelen: contactloze betaling geweigerd of geannuleerd (incl. saldo te laag) (`UC02`, `UC06`)
- [ ] Unit tests voor exact betalen, overbetalen (wisselgeld), te weinig geld (`UC06`) en annulatie (`UC05`)

---

## Epic 4: Productuitgifte per Automaattype (`UC03`)

Na geslaagde betaling geeft de automaat het product vrij via het uitgiftevak op een manier die past bij het type automaat (snoep-, drank- of koffieautomaat).

### C++ Domeinlogica
- [ ] Polymorfe uitgiftemethode `dispense()` uitwerken in `VendingMachine` en specialiseren in de subklassen (`UC03`)
- [ ] `CandyMachine`: spiraalrotatie simuleren en oudste item uit de FIFO-wachtrij van het vak verwijderen (`UC03`)
- [ ] `DrinkMachine`: koelingsstatus controleren en drankproduct uit de FIFO-wachtrij vrijgeven (`UC03`)
- [ ] `CoffeeMachine`: koffiebereiding met gekozen supplementen uitvoeren en ingrediëntenvoorraad verlagen (`UC03`, `UC07`)
- [ ] Uitgiftestatus en hardwarefouten detecteren (bijv. geblokkeerde spiraal of defecte koeling) en doorgeven aan foutlogger (`UC03`, `UC11`)

### Qt Widgets UI
- [ ] Visueel uitgiftevak toevoegen waar het vrijgegeven product verschijnt (met automaatspecifieke feedback, bv. "Spiraal draait", "Koffie wordt gezet") (`UC03`)
- [ ] Knop of actie "Product uitnemen" voorzien om het uitgiftevak weer vrij te maken voor de volgende klant (`UC03`)

### Foutafhandeling & Tests
- [ ] Voorkomen dat geld wordt afgeschreven of juiste terugbetaling uitvoeren als uitgifte mislukt door een hardwarefout (`UC03`, `UC05`)
- [ ] Unit tests voor uitgifte per automaattype en correcte verlaging van de voorraad (`UC03`)

---

## Epic 5: Beheer, Voorraad, Prijzen & Geldbeheer (`UC08`, `UC09`, `UC10`)

De bijvuller en beheerder kunnen vakken bijvullen (achteraan de rij aansluiten via FIFO-queue), voorraadtellers resetten, prijzen wijzigen, de geldkassa legen en wisselgeldbuisjes aanvullen.

### C++ Domeinlogica
- [ ] `std::queue` (FIFO) voorraadstructuur per vak implementeren zodat nieuw toegevoegde producten achteraan de rij komen (`UC08`)
- [ ] Bijvulfunctie implementeren: vak openen/vullen tot maximale capaciteit en voorraadteller bijwerken/resetten (`UC08`)
- [ ] Prijsbeheer implementeren: verkoopprijs van een specifiek vak of product aanpassen (`UC09`)
- [ ] Geldbeheer (`CashRegister` / `CoinTubes`) implementeren: geldkassa uitlezen en legen, wisselgeldbuisjes per coupure aanvullen en tellers bijwerken (`UC10`)

### Qt Widgets UI
- [ ] Beheer-/bijvulscherm bouwen (met toegangscontrole/servicemodus zodat klanten dit niet zien)
- [ ] Voorraadtabel maken met huidige voorraad per vak (inclusief FIFO-rij weergave) en knoppen om vakken aan te vullen en tellers te resetten (`UC08`)
- [ ] Prijseditor toevoegen per vak/product met directe update in de klantweergave (`UC09`)
- [ ] Geldbeheer-paneel bouwen met overzicht van de geldkassa ("Kassa legen") en invoervelden/knoppen per wisselgeldbuisje ("Buisje aanvullen") (`UC10`)

### Foutafhandeling & Tests
- [ ] Validatie op invoer: geen negatieve prijzen (`UC09`), maximale vak- en buiscapaciteit niet overschrijden (`UC08`, `UC10`)
- [ ] Unit tests voor FIFO-volgorde (oudste product wordt eerst uitgegeven na bijvullen), prijswijzigingen en kassa-/buisjessaldi (`UC08`, `UC09`, `UC10`)

---

## Epic 6: Logging, Foutcodes & Technische Diagnose (`UC11`)

De technieker kan logbestanden en foutcodes uitlezen (bijv. geblokkeerde spiraal of defecte koeling) om storingen snel te diagnosticeren.

### C++ Domeinlogica
- [ ] Foutcodesysteem definiëren (`ErrorCode` enum / struct met o.a. geblokkeerde spiraal, defecte koeling, wisselgeldtekort, betalingsfout) (`UC11`)
- [ ] `ErrorLogger` klasse maken die gebeurtenissen met timestamp, ernstgraad, foutcode en beschrijving registreert (`UC11`)
- [ ] Logpersistentie implementeren: logs wegschrijven naar en uitlezen uit een lokaal logbestand (bijv. `.log` of `.json`) (`UC11`)

### Qt Widgets UI
- [ ] Technieker-tabblad bouwen met tabel/lijstweergave van uitgelezen logbestanden (`UC11`)
- [ ] Filter- en zoekmogelijkheid voorzien (op datum, ernstgraad of foutcode) en knop om logbestand opnieuw in te lezen (`UC11`)
- [ ] Simulatiepaneel (optioneel voor demo/testen) om een fout zoals "geblokkeerde spiraal" of "defecte koeling" te triggeren (`UC11`)

### Foutafhandeling & Tests
- [ ] Veilig omgaan met ontbrekend, leeg of onleesbaar logbestand bij opstarten (`UC11`)
- [ ] Unit tests voor het loggen, serialiseren en terug uitlezen van foutcodes (`UC11`)
