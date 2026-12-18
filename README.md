# vendingmachine

Een configureerbare verkoopautomaat (snoep, drank, koffie) in **C++17** met **Qt 6 Widgets** en **CMake**.
Links stel je de automaat in met de configurator, rechts zie je de automaten zelf (voor- en achterkant).

> Werk je met een AI-coding agent? Die moet eerst [`AGENTS.md`](AGENTS.md) lezen: dit is een **OOP-project**.

## Vereisten

- **Qt 6.3 of nieuwer** (getest met Qt 6.12, kit *Desktop Qt 6.x MinGW 64-bit*), met deze modules:
  - **Qt Widgets** en **Qt Test** (standaard aanwezig)
  - **Qt Multimedia** – nodig voor de betaalgeluiden en **niet standaard geïnstalleerd**
- Qt Creator (wordt met Qt mee geïnstalleerd)

### Qt Multimedia bijzetten

Krijg je bij het bouwen de fout
`Could not find a package configuration file provided by "Qt6Multimedia"`, dan ontbreekt de module:

1. Open de **Qt Maintenance Tool** (`C:\Qt\MaintenanceTool.exe`).
2. Kies **Add or remove components**.
3. Vink bij jouw Qt-versie **Additional Libraries → Qt Multimedia** aan en installeer.
4. In Qt Creator: **Build → Run CMake**.

## Project runnen in Qt Creator

1. **Openen:** *File → Open File or Project…* → kies `CMakeLists.txt` in deze map.
   Kies bij de eerste keer de kit *Desktop Qt 6.x MinGW 64-bit* en klik **Configure Project**.
2. **Na elke `git pull`:** *Build → Run CMake* (er kunnen nieuwe bestanden bijgekomen zijn).
3. **Run-target kiezen:** klik linksonder op het computer-icoon en kies wat je wil starten:

   | Run-target | Wat het is |
   |---|---|
   | `vendingmachine` | de volledige app: configurator + automaten |
   | `geluiddemo` | klein venster om de betaalgeluiden uit te proberen (enkel met `BOUW_DEMO=ON`, zie hieronder) |

4. Druk op **Run** (groene pijl of `Ctrl+R`).

### Betalen in de app

1. Kies een product door de code (bijv. `A1`) op het keypad in te geven en te bevestigen.
   De vakken in de vitrine tonen enkel het aanbod; erop klikken doet niets.
2. Betaal op één van deze manieren:
   - **Munten**: klik op de gleuf *Munten* en kies een munt. Herhaal tot het bedrag betaald is;
     het display toont wat er nog te betalen is.
   - **Biljetten**: klik op de gleuf *Biljetten* en kies een biljet. Het wisselgeld komt in munten.
   - **Contactloos**: klik op *Contactloos*.
3. Bij elke munt, elk biljet of een goedgekeurde kaart hoor je een geluid; is alles betaald,
   dan volgt het succesdeuntje en na 2 seconden **BAM BAM**.
4. **Annuleer** geeft het ingeworpen geld terug.

Per aankoop gebruik je één betaalwijze. Op de achterkant (pijl naast de automaat) zie je de
wisselgeldbuisjes en de kassa, en kan je de buisjes aanvullen en de kassa legen.
Melk & suiker kan je enkel kiezen bij een koffieautomaat.
Rechtsonder in de statusbalk zet je de achtergrondmuziek aan of uit en regel je met de slider
de intensiteit (0–100 %).

Nog niet klaar: het product verschijnt nog niet in het uitgiftevak.

## Wat wordt er gebouwd?

Standaard bouwt het project **enkel de app** (`vendingmachine`), zodat bouwen snel gaat.
De tests en de geluiddemo zet je aan met een CMake-optie:

| Optie | Standaard | Bouwt ook |
|---|---|---|
| `BOUW_TESTS` | `OFF` | alle unit tests (Qt Test) |
| `BOUW_DEMO` | `OFF` | `geluiddemo` |

**In Qt Creator:** *Projects* (links) → *Build* → *CMake* → zoek `BOUW_TESTS` of `BOUW_DEMO`,
vink aan en klik **Run CMake**. Uitzetten gaat op dezelfde manier.

## Tests

Alle tests gebruiken **Qt Test** en staan in [`tests/`](tests/): één testprogramma per klasse.
Zet eerst `BOUW_TESTS` aan (zie hierboven).

- **Qt Creator:** *Tools → Tests → Run All Tests* (resultaten in het paneel *Test Results*).
- **Commandolijn:** bouw met `-DBOUW_TESTS=ON` (zie hieronder), daarna `ctest --test-dir build --output-on-failure`.

## Bouwen via de commandolijn (Windows)

Zet eerst de tools van Qt in het `PATH` (pas `6.12.0` aan naar jouw versie):

```powershell
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;C:\Qt\6.12.0\mingw_64\bin;" + $env:PATH
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:\Qt\6.12.0\mingw_64   # enkel de app
cmake --build build
.\build\vendingmachine.exe                    # de app

# Met tests (en demo):
cmake -S . -B build -DBOUW_TESTS=ON -DBOUW_DEMO=ON
cmake --build build
ctest --test-dir build --output-on-failure   # alle tests
```

## Mappen

| Map | Inhoud |
|---|---|
| `interfaces/` | afgesproken interfaces tussen de teams (`Betaling`, `Productuitgifte`, `AutomaatListener`) |
| `src/domain/` | domeinlogica, puur C++: betalingen, geldbeheer, wisselgeld (team A) |
| `src/configuratie/` | ontwerp van een automaat voor de configurator |
| `src/audio/` | betaalgeluiden: deuntjes en afspelen via Qt Multimedia |
| `levering/` | productlevering (team C) |
| `ui/` | Qt-widgets: automaat, configurator, koppeling met de betalingen |
| `demo/` | `geluiddemo` |
| `tests/` | Qt Test-tests, met test doubles in `tests/doubles/` |
| `docs/` | epics en ontwerpdocumenten |

## Planning & Epics

Zie [docs/EPICS.md](docs/EPICS.md) voor de volledige takenlijst opgedeeld in Epics op basis van de use cases (`UC01`–`UC11`).
Zie [docs/UML.md](docs/UML.md) voor het UML-overzicht van alle lagen en klassen in het project.
Zie [docs/PRODUCTLEVERING.md](docs/PRODUCTLEVERING.md) voor het klassenontwerp, de UML-diagrammen en de 2-persoons taakverdeling voor Team C (Productlevering).
