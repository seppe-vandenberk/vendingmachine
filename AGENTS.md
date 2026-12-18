# AGENTS.md – Regels voor alle coding agents

Dit bestand geldt voor **elke** AI-coding agent (Claude Code, Copilot, Codex, Cursor, …) die in deze repository werkt.
Lees het volledig vóór je code schrijft of wijzigt.

> ## ⚠️ HOOFDREGEL: dit is een OOP-project
> Dit project is een opdracht voor **Objectgeoriënteerd Programmeren**. Alle code moet objectgeoriënteerd zijn.
> Code die werkt maar niet OOP is, is **fout** en moet herschreven worden.
> Twijfel je tussen een snelle oplossing en een nette OOP-oplossing: kies **altijd** de OOP-oplossing.

---

## 1. Project in het kort

- Een configureerbare verkoopautomaat (snoep, drank, koffie) in **C++17** met **Qt 6 Widgets** en **CMake**.
- Use cases, epics en taken: [`docs/EPICS.md`](docs/EPICS.md).
- Afgesproken interfaces: map [`interfaces/`](interfaces/).

## 2. Verplichte OOP-regels

### 2.1 Alles zit in klassen
- **Geen** logica in vrije functies, globale variabelen of `main.cpp`. `main.cpp` maakt alleen objecten aan en start de app.
- Elke klasse heeft **één duidelijke verantwoordelijkheid** (Single Responsibility). Doet een klasse twee dingen: splitsen.
- Geen "god classes" die alles regelen. `Automaat` **coördineert**; het echte werk zit in de onderdelen (`Betaling`, `Productuitgifte`, `Voorraadbeheer`, `Geldbeheer`, `Logboek`).

### 2.2 Encapsulatie
- Datamembers zijn **altijd `private`** (of `protected` als een subklasse ze echt nodig heeft). Nooit `public` data.
- Toegang via methodes met betekenis (`ontvang(bedrag)`, `vulAan(product)`), niet blind via setters voor elk veld.
- Een object bewaakt zijn eigen geldige toestand: valideer in de constructor en in methodes (bijv. prijs > 0, veelvoud van 5 cent).
- Gebruik `const` correct: methodes die niets wijzigen zijn `const`, parameters die niet wijzigen zijn `const &`.

### 2.3 Abstractie & interfaces
- Programmeer **tegen de interface, niet tegen de implementatie**. Code buiten een betaalsysteem kent alleen `Betaling`, nooit `Muntbetaling` rechtstreeks.
- Een interface in C++ = een klasse met **alleen pure virtual methodes** (`= 0`) en een **`virtual` destructor** (`virtual ~X() = default;`).
- Elke klasse met minstens één `virtual` methode heeft een `virtual` destructor.
- Bij het overschrijven: **altijd `override`** schrijven.

### 2.4 Overerving vs. compositie
- **Compositie boven overerving.** Een `Automaat` *heeft* een `Betaling` en een `Productuitgifte`; hij *is* er geen.
- Overerving alleen bij een echte **is-een**-relatie: `Snoepautomaat` is een `Automaat`, `Bijvuller` is `Personeel`.
- Maak **nooit** combinatieklassen zoals `KoffieautomaatMetMunten`. Combineer via compositie (Strategy).
- Geen `dynamic_cast` / type-checks om gedrag te kiezen: gebruik **polymorfisme** (virtuele methodes).

### 2.5 Design patterns (afgesproken)
Gebruik deze patronen waar ze passen, en noem ze in een commentaar bij de klasse:

| Pattern | Waar |
|---------|------|
| Strategy | `Betaling`, `Productuitgifte` (inwisselbaar in de configurator) |
| Template Method | `Automaat::verkoop()`: selecteer → betaal → lever → wisselgeld |
| Factory | `AutomaatFactory` maakt het juiste automaattype |
| Builder | `AutomaatBuilder` voor de configurator |
| State | toestanden van de automaat (Klaar, ProductGekozen, Betalen, Leveren, Onderhoud, Defect) |
| Observer | `AutomaatListener` om de UI te updaten |
| Decorator *(optioneel)* | koffie-opties (melk, suiker) |

Geen if/else- of switch-ketens op een "type"-veld: dat is een teken dat er een pattern of polymorfisme ontbreekt.

### 2.6 Geheugen & eigenaarschap
- **Geen kale `new`/`delete`.** Gebruik `std::unique_ptr` voor eigenaarschap en referenties of `const &` voor gebruik zonder eigenaarschap.
- `std::shared_ptr` alleen als er echt gedeeld eigenaarschap is.
- Uitzondering: Qt-widgets met een parent (Qt ruimt die zelf op).

### 2.7 Logica los van de UI
- Domeinklassen (automaat, betaling, voorraad, …) gebruiken **geen Qt**: alleen standaard C++. Zo zijn ze los te testen.
- De Qt-UI (`MainWindow`, configurator) **roept** de domeinklassen aan en luistert via `AutomaatListener`. Geen business-logica in UI-klassen of slots.

## 3. Afspraken in de code

- **Bedragen altijd in eurocent als `int`**, nooit `double` of `float`.
- **Namen in het Nederlands**, zoals in het ontwerp: `Betaling`, `Muntbetaling`, `getResterendCent()`.
  - Klassen: `PascalCase` · methodes en variabelen: `camelCase` · datamembers: prefix `m_` (bijv. `m_ontvangenCent`).
- **Eén klasse per `.h`/`.cpp`-paar**, bestandsnaam = klassenaam (`Muntbetaling.h`, `Muntbetaling.cpp`).
- Header guards (`#ifndef KLASSE_H`) zoals in de bestaande headers.
- Nieuwe bestanden **toevoegen aan `CMakeLists.txt`**, anders worden ze niet gebouwd en zie je ze niet in Qt Creator.
- Kort commentaar bij elke klasse: verantwoordelijkheid, welk team, welke use case(s).

## 3b. Tests (ook OOP)

- Domeinlogica zit in de bibliotheek `domain` (zie `CMakeLists.txt`); de app en de tests linken ertegen.
- Tests gebruiken **Qt Test**, in de map `tests/`:
  - **één testklasse per domeinklasse** (`TestMuntbetaling` test `Muntbetaling`), in een eigen `.cpp`-bestand en een eigen testprogramma;
  - testklasse = `QObject` met elke test als `private slot`; gedeelde opzet in `init()` (draait vóór elke test), niet in globale variabelen;
  - meerdere invoerwaarden via data-driven tests (`test_data()` + `QFETCH`);
  - testnamen beschrijven het gedrag (`annulerenGeeftExactDezelfdeMunten`) en vermelden de use case in een commentaar.
- Afhankelijkheden van buitenaf (terminal, hardware, …) vervang je door een **test double** die de interface implementeert, in `tests/doubles/` (bijv. `NepTerminal`). Zet nooit testcode in de domeinklassen.
- Nieuwe test registreren: `voeg_test_toe(TestKlasse)` in `tests/CMakeLists.txt`.
- Tests worden enkel gebouwd met de CMake-optie **`BOUW_TESTS=ON`** (standaard `OFF`, zodat een gewone build alleen de app maakt). Agents configureren dus met `-DBOUW_TESTS=ON`, best in een eigen build-map (niet die van Qt Creator).
- Uitvoeren: Qt Creator → *Tools → Tests → Run All Tests*, of `ctest` in de build-map. Alle tests moeten slagen vóór je commit.

## 4. Interfaces zijn een contract

De headers in `interfaces/` zijn afgesproken tussen de teams:

| Interface | Team | Use cases |
|-----------|------|-----------|
| `interfaces/Betaling.h` | A | UC02, UC04, UC05, UC06 |
| `interfaces/Productuitgifte.h` | C | UC03 |
| `interfaces/AutomaatListener.h` | B | FR6 (UI updaten) |

- **Wijzig een interface niet** zonder dat de gebruiker daar expliciet om vraagt. Andere teams bouwen erop.
- Implementaties komen in hun eigen bestanden en erven van de interface (`class Muntbetaling : public Betaling`).

## 5. Werkwijze voor agents

1. Lees dit bestand, `docs/EPICS.md` en de relevante interface vóór je begint.
2. Werk binnen het epic/team waarvoor je gevraagd wordt; wijzig geen code van andere teams zonder te vragen.
3. Ontwerp eerst de klassen (verantwoordelijkheid, relaties), schrijf dan de code.
4. Controleer na het schrijven elke regel van sectie 2 en 3. Voldoet iets niet: herschrijf het.
5. Zorg dat het project nog compileert en dat alle tests slagen; schrijf tests voor nieuwe klassen.
6. Commit of push alleen als de gebruiker daarom vraagt. Haal eerst de laatste versie binnen (`git pull --rebase`), want meerdere mensen werken op `main`.
