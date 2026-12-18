# Productlevering (Team C) – Architectuur, UML & Taakverdeling

Dit document beschrijft het volledige ontwerp, de benodigde C++-klassen, de UML-diagrammen en de taakverdeling voor **2 programmeurs (elk met eigen AI-agent)** voor het onderdeel **Productlevering (Team C)**.

Alle leveringssystemen implementeren de afgesproken interface [`Productuitgifte`](../interfaces/Productuitgifte.h).

---

## 1. Scope & Use Cases

- **UC03 – Product ontvangen:** Het gekozen product vrijgeven via het uitgiftevak, afhankelijk van het automaattype:
  - **Snoepautomaat** → `SpiraalUitgifte`
  - **Drankautomaat** → `LiftUitgifte`
  - **Koffieautomaat** → `KoffieBereiding`
- **UC07 – Melk & suiker bij de koffie:** Supplementen selecteren en meenemen in bereiding/prijs.
- **UC08 (koppeling) – FIFO-voorraad:** Bij uitgifte wordt altijd het **voorste/oudste** product uit het `Vak` gehaald.
- **FR1:** `kanLeveren(const Vak &vak)` controleert vóór levering of levering mogelijk is (voorraad + hardwarestatus).
- **FR3 / UC11:** Als `lever(Vak &vak)` `false` teruggeeft, kan de aanroeper de concrete foutstatus opvragen en doorgeven aan `FoutcodeBeheer`.

---

## 2. UML Klassendiagram

```mermaid
classDiagram
    class Productuitgifte {
        <<interface>>
        +~Productuitgifte()
        +kanLeveren(const Vak& vak) bool*
        +lever(Vak& vak) bool*
    }

    class LeveringFout {
        <<enumeration>>
        GeenFout
        VakLeeg
        UitgiftevakVol
        SpiraalGeblokkeerd
        LiftGeblokkeerd
        KoelingDefect
        IngredientOp
        BereidingMislukt
    }

    class SpiraalUitgifte {
        -bool m_spiraalGeblokkeerd
        -LeveringFout m_laatsteFout
        -Uitgiftevak* m_uitgiftevak
        +SpiraalUitgifte(Uitgiftevak* uitgiftevak)
        +kanLeveren(const Vak& vak) bool
        +lever(Vak& vak) bool
        +setSpiraalGeblokkeerd(bool geblokkeerd) void
        +isSpiraalGeblokkeerd() bool
        +getLaatsteFout() LeveringFout
    }

    class LiftUitgifte {
        -bool m_liftGeblokkeerd
        -bool m_koelingOk
        -double m_temperatuurC
        -LeveringFout m_laatsteFout
        -Uitgiftevak* m_uitgiftevak
        +LiftUitgifte(Uitgiftevak* uitgiftevak)
        +kanLeveren(const Vak& vak) bool
        +lever(Vak& vak) bool
        +setLiftGeblokkeerd(bool geblokkeerd) void
        +setKoelingOk(bool ok) void
        +setTemperatuur(double tempC) void
        +getLaatsteFout() LeveringFout
    }

    class KoffieOpties {
        -int m_melkNiveau
        -int m_suikerNiveau
        -int m_meerprijsCentPerEenheid
        +KoffieOpties(int melk = 0, int suiker = 0)
        +getMelkNiveau() int
        +setMelkNiveau(int niveau) void
        +getSuikerNiveau() int
        +setSuikerNiveau(int niveau) void
        +berekenMeerprijsCent() int
        +omschrijving() QString
    }

    class KoffieBereiding {
        -int m_waterMl
        -int m_bonenGram
        -int m_melkMl
        -int m_suikerGram
        -bool m_zetgroepDefect
        -KoffieOpties m_opties
        -LeveringFout m_laatsteFout
        -Uitgiftevak* m_uitgiftevak
        +KoffieBereiding(Uitgiftevak* uitgiftevak)
        +kanLeveren(const Vak& vak) bool
        +lever(Vak& vak) bool
        +setOpties(const KoffieOpties& opties) void
        +getOpties() KoffieOpties
        +vulIngredienten(int waterMl, int bonenG, int melkMl, int suikerG) void
        +setZetgroepDefect(bool defect) void
        +getLaatsteFout() LeveringFout
    }

    class Uitgiftevak {
        -bool m_bevatProduct
        -QString m_productNaam
        -QString m_detailMelding
        +plaatsProduct(const QString& naam, const QString& detail) bool
        +neemUit() QString
        +bevatProduct() bool
        +getProductNaam() QString
        +getDetailMelding() QString
        +reset() void
    }

    class Vak {
        <<Team B - extern>>
        +getCode() QString
        +getProductNaam() QString
        +heeftVoorraad() bool
        +neemVolgendProduct() QString
    }

    class FoutcodeBeheer {
        <<Team B/C - extern>>
        +registreerFout(LeveringFout fout, const QString& context) void
    }

    Productuitgifte <|.. SpiraalUitgifte
    Productuitgifte <|.. LiftUitgifte
    Productuitgifte <|.. KoffieBereiding

    SpiraalUitgifte --> Uitgiftevak : plaatst product in
    LiftUitgifte --> Uitgiftevak : plaatst product in
    KoffieBereiding --> Uitgiftevak : plaatst koffie in
    KoffieBereiding *-- KoffieOpties : gebruikt voor UC07

    SpiraalUitgifte ..> LeveringFout
    LiftUitgifte ..> LeveringFout
    KoffieBereiding ..> LeveringFout

    Productuitgifte ..> Vak : gebruikt
    SpiraalUitgifte ..> FoutcodeBeheer : fout reden
    LiftUitgifte ..> FoutcodeBeheer : fout reden
    KoffieBereiding ..> FoutcodeBeheer : fout reden
```

---

## 3. UML Sequentiediagram (UC03 & Foutafhandeling FR3)

```mermaid
sequenceDiagram
    actor Klant
    participant Automaat
    participant Uitgifte as Productuitgifte
    participant Vak as Vak (FIFO)
    participant Uitgiftevak
    participant FoutLog as FoutcodeBeheer

    Klant->>Automaat: Betaling voltooid voor vak A1
    Automaat->>Uitgifte: kanLeveren(vak)
    Uitgifte->>Vak: heeftVoorraad()
    Vak-->>Uitgifte: true
    Uitgifte-->>Automaat: true

    Automaat->>Uitgifte: lever(vak)
    alt Hardware en voorraad OK
        Uitgifte->>Vak: neemVolgendProduct()
        Vak-->>Uitgifte: productNaam
        Uitgifte->>Uitgiftevak: plaatsProduct(productNaam, detail)
        Uitgiftevak-->>Uitgifte: true
        Uitgifte-->>Automaat: true
        Automaat-->>Klant: Product klaar in uitgiftevak
        Klant->>Uitgiftevak: neemUit()
    else Hardwarefout (bv. spiraal geblokkeerd / koeling defect)
        Uitgifte-->>Automaat: false
        Automaat->>FoutLog: meld fout (getLaatsteFout)
        Automaat-->>Klant: Levering mislukt / terugbetaling
    end
```

---

## 4. Overzicht van Alle Klassen & Bestanden

Voorgestelde mappenstructuur zodat beide programmeurs zo weinig mogelijk in elkaars bestanden werken:

```text
interfaces/
  Productuitgifte.h          (reeds aanwezig - vast contract!)
levering/
  LeveringFout.h             (gedeelde enum + foutCodeNaarTekst helper)
  SpiraalUitgifte.h/.cpp     (Persoon 1 - Snoepautomaat)
  LiftUitgifte.h/.cpp        (Persoon 1 - Drankautomaat)
  KoffieOpties.h/.cpp        (Persoon 2 - Melk & suiker UC07)
  KoffieBereiding.h/.cpp     (Persoon 2 - Koffieautomaat)
  Uitgiftevak.h/.cpp         (Persoon 2 - Aflevervak voor klant)
ui/                          (of widgets in levering/ui/)
  KoffieOptiesWidget.h/.cpp  (Persoon 2 - UI melk & suiker)
  UitgiftevakWidget.h/.cpp   (Persoon 2 - UI product ophalen)
  HardwareSimulatieWidget.h/.cpp (Persoon 1 - optionele UI om spiraal/koeling-fout te testen)
tests/
  test_fysieke_levering.cpp  (Persoon 1 - tests SpiraalUitgifte & LiftUitgifte)
  test_koffie_uitgiftevak.cpp (Persoon 2 - tests KoffieBereiding, KoffieOpties & Uitgiftevak)
```

### Contractafspraak met Team B (`Vak`)
Omdat `Productuitgifte.h` werkt met `Vak &vak` (en `Vak` door Team B beheerd wordt), spreken we minstens deze operaties op `Vak` af (of gebruiken tijdelijk een test-stub totdat Team B `Vak.h` pusht):
- `bool heeftVoorraad() const`
- `QString getCode() const` (of `std::string`)
- `QString getProductNaam() const`
- `QString neemVolgendProduct()` (haalt oudste item vooraan uit de FIFO-queue bij succesvolle uitgifte)

---

## 5. Taakverdeling voor 2 Personen

### Stap 0 – Gezamenlijke Start (samen of door één iemand eerst pushen)
- [ ] `levering/LeveringFout.h` aanmaken met `enum class LeveringFout` en hulpfunctie `foutNaarOmschrijving(LeveringFout)`
- [ ] `Vak`-interface/methodes afstemmen met Team B (zodat `SpiraalUitgifte`, `LiftUitgifte` en `KoffieBereiding` hetzelfde `Vak` gebruiken)
- [ ] `Uitgiftevak.h` interface-signaturen vastleggen zodat Persoon 1 deze al kan aanroepen

---

### Deel A – Persoon 1 (Wij): Fysieke Levering (`SpiraalUitgifte` & `LiftUitgifte`)

**Focus:** Snoepautomaat (spiraal), Drankautomaat (lift + koeling), en hardwarefout-simulatie.

- [ ] **`SpiraalUitgifte` implementeren (`levering/SpiraalUitgifte.h` & `.cpp`)**
  - Erft over van `Productuitgifte`
  - `kanLeveren(const Vak &vak)`: controleert `vak.heeftVoorraad()`, `!m_spiraalGeblokkeerd` en of `m_uitgiftevak` vrij is (`!m_uitgiftevak->bevatProduct()`)
  - `lever(Vak &vak)`: controleert `kanLeveren`, zet bij fout `m_laatsteFout` (bv. `VakLeeg`, `SpiraalGeblokkeerd`, `UitgiftevakVol`) en returnt `false`; bij succes neemt product uit `vak` en plaatst het in `Uitgiftevak`
  - Methods voor foutsimulatie: `setSpiraalGeblokkeerd(bool)` & `getLaatsteFout()`
- [ ] **`LiftUitgifte` implementeren (`levering/LiftUitgifte.h` & `.cpp`)**
  - Erft over van `Productuitgifte`
  - Houdt `m_liftGeblokkeerd`, `m_koelingOk` en optioneel `m_temperatuurC` (bv. max `8.0 °C` voor gekoelde drank) bij
  - `kanLeveren(const Vak &vak)`: controleert voorraad, liftstatus, koeling en vrij `Uitgiftevak`
  - `lever(Vak &vak)`: haalt product uit `vak` (FIFO) en plaatst in `Uitgiftevak`; bij defecte koeling of geblokkeerde lift wordt er **geen** product uit `vak` verwijderd en returnt `false` met juiste `LeveringFout`
- [ ] **Optioneel UI-paneel voor technieker/demo (`HardwareSimulatieWidget`)**
  - Toggle/checkboxes om `SpiraalGeblokkeerd`, `LiftGeblokkeerd` en `KoelingDefect` te simuleren voor **UC11**
- [ ] **Unit tests schrijven (`tests/test_fysieke_levering.cpp`)**
  - Test `SpiraalUitgifte`: normale levering, leeg vak, geblokkeerde spiraal (voorraad blijft intact!)
  - Test `LiftUitgifte`: normale levering, defecte koeling / te hoge temperatuur, geblokkeerde lift, vol uitgiftevak

---

### Deel B – Persoon 2 (Andere coder + agent): Koffiebereiding, Supplementen & `Uitgiftevak`

**Focus:** Koffieautomaat (`UC03` + `UC07`) en het gedeelde `Uitgiftevak` waar alle geleverde producten terechtkomen.

- [ ] **`Uitgiftevak` implementeren (`levering/Uitgiftevak.h` & `.cpp`)**
  - Houdt staat bij of er een product klaarstaat (`m_bevatProduct`, `m_productNaam`, `m_detailMelding`)
  - `plaatsProduct(...)`: weigert (`false`) als er nog een niet-opgehaald product in ligt
  - `neemUit()`: geeft product terug en maakt het vak weer vrij voor de volgende levering
- [ ] **`KoffieOpties` / Supplementen implementeren (`levering/KoffieOpties.h` & `.cpp`)** — **UC07**
  - Keuzes voor `melkNiveau` (bv. `0` = geen, `1` = normaal, `2` = extra) en `suikerNiveau` (bv. `0`–`3`)
  - Berekening van eventuele meerprijs in eurocent (`int`, conform `Betaling.h`)
  - Leesbare omschrijving genereren voor het uitgiftevak (bv. `"Espresso (met melk, 2x suiker)"`)
- [ ] **`KoffieBereiding` implementeren (`levering/KoffieBereiding.h` & `.cpp`)** — **UC03 & UC07**
  - Erft over van `Productuitgifte`
  - Houdt interne ingrediënten bij (`waterMl`, `bonenGram`, `melkMl`, `suikerGram`) + `m_zetgroepDefect`
  - `kanLeveren(const Vak &vak)`: controleert `vak.heeftVoorraad()`, voldoende water/bonen + gevraagde melk/suiker uit `KoffieOpties`, `!m_zetgroepDefect` en vrij `Uitgiftevak`
  - `lever(Vak &vak)`: verbruikt benodigde ingrediënten, haalt koffie-item uit `vak` en plaatst bereide koffie incl. supplement-omschrijving in `Uitgiftevak`
  - Bijvulfunctie `vulIngredienten(...)` t.b.v. bijvuller (`UC08`)
- [ ] **Qt UI-widgets maken**
  - `KoffieOptiesWidget`: schermpje/paneel met knoppen of spinboxes voor **Melk** en **Suiker** (`UC07`)
  - `UitgiftevakWidget`: toont het afgeleverde product + knop **"Product uitnemen"**
- [ ] **Unit tests schrijven (`tests/test_koffie_uitgiftevak.cpp`)**
  - Test `Uitgiftevak`: plaatsen, weigeren indien vol, uitnemen
  - Test `KoffieOpties`: meerprijsberekening en omschrijving
  - Test `KoffieBereiding`: normale bereiding met melk & suiker, onvoldoende melk/water (`IngredientOp`), zetgroepdefect (`BereidingMislukt`)

---

### Stap 3 – Gezamenlijke Integratie
- [ ] Alle nieuwe `.h`/`.cpp` bestanden toevoegen aan `CMakeLists.txt`
- [ ] `SpiraalUitgifte`, `LiftUitgifte` en `KoffieBereiding` koppelen in de automaatklasse (`Automaat` / `MainWindow`)
- [ ] Controleren dat een `false`-return van `lever()` de foutstatus meldt aan `FoutcodeBeheer` (FR3) en dat `AutomaatListener::automaatGewijzigd()` wordt aangeroepen
- [ ] Volledige build & tests draaien:
  ```sh
  cmake -S . -B build -DCMAKE_PREFIX_PATH=<path-to-Qt>/6.x/<kit>
  cmake --build build
  ctest --test-dir build --output-on-failure
  ```
