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
   | `geluiddemo` | klein venster om de betaalgeluiden uit te proberen (munt, biljet, contactloos) |

4. Druk op **Run** (groene pijl of `Ctrl+R`).

### Betalen in de app

1. Kies een product: klik op een vak of typ een code (bijv. `A1`) op het keypad.
2. Klik **Contactloos** → je hoort de akkoord-piepjes, daarna het succesdeuntje en na 2 seconden **BAM BAM**.

Nog niet klaar: de munt- en biljetgleuven zijn nog niet klikbaar (gebruik daarvoor `geluiddemo`),
en het product verschijnt nog niet in het uitgiftevak.

## Tests

Alle tests gebruiken **Qt Test** en staan in [`tests/`](tests/): één testprogramma per klasse.

- **Qt Creator:** *Tools → Tests → Run All Tests* (resultaten in het paneel *Test Results*).
- **Commandolijn:** zie hieronder, en daarna `ctest --test-dir build --output-on-failure`.

## Bouwen via de commandolijn (Windows)

Zet eerst de tools van Qt in het `PATH` (pas `6.12.0` aan naar jouw versie):

```powershell
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;C:\Qt\6.12.0\mingw_64\bin;" + $env:PATH
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:\Qt\6.12.0\mingw_64
cmake --build build
ctest --test-dir build --output-on-failure   # alle tests
.\build\vendingmachine.exe                    # de app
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
Zie [docs/PRODUCTLEVERING.md](docs/PRODUCTLEVERING.md) voor het klassenontwerp, de UML-diagrammen en de 2-persoons taakverdeling voor Team C (Productlevering).
