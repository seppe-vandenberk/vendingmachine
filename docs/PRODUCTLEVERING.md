# Productlevering (Team C) – Architectuur, UML & Taakverdeling

Dit document beschrijft het volledige ontwerp, de benodigde C++-klassen, de UML-diagrammen en de taakverdeling in **Deel A** en **Deel B** voor **Team C (Productlevering)**.

> **Belangrijk – Geen UI en geen Qt in domeinklassen:** Conform [`AGENTS.md`](../AGENTS.md) implementeert Team C **uitsluitend pure C++17-domeinlogica in `src/domain/`** (geen Qt-types zoals `QObject` of `QString` in domeinklassen, en geen UI/widgets). Alle leveringssystemen implementeren [`Productuitgifte`](../interfaces/Productuitgifte.h) en melden events via de C++ Observer-interface [`LeveringListener`](../src/domain/LeveringListener.h), zodat een overkoepelende controller/interface (en Qt signals richting UI) later zonder aanpassingen kan koppelen.

---

## 1. Scope & Use Cases

- **UC03 – Product ontvangen:** Het gekozen product vrijgeven afhankelijk van het automaattype:
  - **Snoepautomaat** → `SpiraalUitgifte`
  - **Drankautomaat** → `LiftUitgifte`
  - **Koffieautomaat** → `KoffieBereiding`
- **UC07 – Melk & suiker bij de koffie:** Supplementen kiezen en verwerken tijdens bereiding en prijsberekening in eurocent (`int`).
- **UC08 (koppeling) – FIFO-voorraad:** Bij levering wordt altijd het oudste product vooraan uit het `Vak` gehaald.
- **FR1:** `kanLeveren(const Vak &vak)` controleert vóór levering of voorraad en hardwarestatus in orde zijn.
- **FR3 / UC11:** Als `lever(Vak &vak)` `false` teruggeeft, wordt de concrete `LeveringFout` vastgelegd en via `LeveringListener::onLeveringMislukt(...)` gemeld, zodat de aanroeper dit kan doorgeven aan `FoutcodeBeheer`.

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

    class LeveringListener {
        <<interface>>
        +~LeveringListener()
        +onProductGeleverd(const string& vakCode, const string& productNaam) void*
        +onLeveringMislukt(LeveringFout fout, const string& omschrijving) void*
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

    class BasisUitgifte {
        <<abstract>>
        -bool m_uitgiftevakVol
        -Uitgiftevak* m_uitgiftevak
        -LeveringFout m_laatsteFout
        -string m_laatstGeleverdProduct
        -vector~LeveringListener*~ m_listeners
        +kanLeveren(const Vak& vak) bool
        +lever(Vak& vak) bool
        +getLaatsteFout() LeveringFout
        +getLaatsteFoutOmschrijving() string
        +getLaatstGeleverdProduct() string
        +isUitgiftevakVol() bool
        +setUitgiftevakVol(bool vol) void
        +koppelUitgiftevak(Uitgiftevak* vak) void
        +setListener(LeveringListener* listener) void
        +voegListenerToe(LeveringListener& listener) void
        +verwijderListener(LeveringListener& listener) void
        +foutOmschrijving(LeveringFout fout)$ string
        #controleerLevering(const Vak& vak) LeveringFout*
        #haalProductOp(Vak& vak) string
        #controleerBasisVoorwaarden(const Vak& vak) LeveringFout
    }

    class SpiraalUitgifte {
        -bool m_spiraalGeblokkeerd
        +SpiraalUitgifte()
        +isSpiraalGeblokkeerd() bool
        +setSpiraalGeblokkeerd(bool geblokkeerd) void
        #controleerLevering(const Vak& vak) LeveringFout
    }

    class LiftUitgifte {
        -bool m_liftGeblokkeerd
        -bool m_koelingOk
        -double m_minTemperatuurC
        -double m_maxTemperatuurC
        -double m_temperatuurC
        +LiftUitgifte(double maxTempC = 8.0, double minTempC = 0.0)
        +isLiftGeblokkeerd() bool
        +setLiftGeblokkeerd(bool geblokkeerd) void
        +isKoelingOk() bool
        +setKoelingOk(bool ok) void
        +getTemperatuur() double
        +setTemperatuur(double tempC) void
        +getMinTemperatuur() double
        +getMaxTemperatuur() double
        #controleerLevering(const Vak& vak) LeveringFout
    }

    class KoffieOpties {
        -int m_melkNiveau
        -int m_suikerNiveau
        -int m_meerprijsCentPerEenheid
        +KoffieOpties(int melk = 0, int suiker = 0, int meerprijs = 25)
        +getMelkNiveau() int
        +setMelkNiveau(int niveau) void
        +getSuikerNiveau() int
        +setSuikerNiveau(int niveau) void
        +getMeerprijsCentPerEenheid() int
        +heeftSupplementen() bool
        +berekenMeerprijsCent() int
        +omschrijving() string
        +omschrijving(const string& productNaam) string
    }

    class KoffieBereiding {
        -int m_waterMl
        -int m_bonenGram
        -int m_melkMl
        -int m_suikerGram
        -bool m_zetgroepDefect
        -KoffieOpties m_opties
        +KoffieBereiding()
        +setOpties(const KoffieOpties& opties) void
        +getOpties() KoffieOpties
        +isZetgroepDefect() bool
        +setZetgroepDefect(bool defect) void
        +vulIngredienten(int waterMl, int bonenG, int melkMl, int suikerG) void
        +voegIngredientenToe(int waterMl, int bonenG, int melkMl, int suikerG) void
        +getWaterMl() int
        +getBonenGram() int
        +getMelkMl() int
        +getSuikerGram() int
        #controleerLevering(const Vak& vak) LeveringFout
        #haalProductOp(Vak& vak) string
    }

    class Uitgiftevak {
        -bool m_bevatProduct
        -string m_vakCode
        -string m_productNaam
        -string m_detailMelding
        +plaatsProduct(const string& vakCode, const string& naam, const string& detail = "") bool
        +neemUit() string
        +leegVak() void
        +bevatProduct() bool
        +getVakCode() string
        +getProductNaam() string
        +getDetailMelding() string
    }

    class Vak {
        <<Team B - extern>>
        +getCode() string
        +getProductNaam() string
        +heeftVoorraad() bool
        +neemVolgendProduct() string
    }

    class FoutcodeBeheer {
        <<extern / koppeling via LeveringListener>>
        +registreerFout(LeveringFout fout, const string& context) void
    }

    Productuitgifte <|.. BasisUitgifte
    BasisUitgifte <|-- SpiraalUitgifte
    BasisUitgifte <|-- LiftUitgifte
    BasisUitgifte <|-- KoffieBereiding

    KoffieBereiding *-- KoffieOpties : gebruikt voor UC07
    BasisUitgifte ..> LeveringFout
    BasisUitgifte ..> Vak : gebruikt
    BasisUitgifte --> Uitgiftevak : optioneel gekoppeld
    BasisUitgifte --> LeveringListener : verwittigt
    LeveringListener ..> FoutcodeBeheer : doorgifte
```

---

## 3. UML Sequentiediagram (UC03 & Observer-integratie)

```mermaid
sequenceDiagram
    participant Interface as Integratie-interface / Automaat
    participant Uitgifte as Productuitgifte (BasisUitgifte)
    participant Vak as Vak (FIFO)
    participant Uitgiftevak as Uitgiftevak
    participant Listener as LeveringListener (FoutLog / UI-brug)

    Interface->>Uitgifte: kanLeveren(vak)
    Uitgifte->>Vak: heeftVoorraad()
    Vak-->>Uitgifte: true
    Uitgifte-->>Interface: true

    Interface->>Uitgifte: lever(vak)
    alt Hardware, uitgiftevak en voorraad OK
        Uitgifte->>Vak: neemVolgendProduct()
        Vak-->>Uitgifte: productNaam
        Uitgifte->>Uitgiftevak: plaatsProduct(vakCode, productNaam)
        Uitgifte->>Listener: onProductGeleverd(vakCode, productNaam)
        Uitgifte-->>Interface: true
    else Fout (spiraal geblokkeerd / koeling defect / ingredient op / vak vol)
        Uitgifte->>Listener: onLeveringMislukt(fout, omschrijving)
        Uitgifte-->>Interface: false
    end
```

---

## 4. Overzicht van Alle Klassen & Bestanden

Geen UI-bestanden en geen Qt in Team C; alles zit zuiver in `src/domain/` + unit tests:

```text
interfaces/
  Productuitgifte.h          (reeds aanwezig - vast contract)
src/domain/
  LeveringFout.h             (Stap 0 - gedeelde fout-enum)
  LeveringListener.h         (Stap 0 - C++ Observer-interface)
  BasisUitgifte.h/.cpp       (Deel A - gedeelde Productuitgifte-basisklasse)
  SpiraalUitgifte.h/.cpp     (Deel A - Snoepautomaat)
  LiftUitgifte.h/.cpp        (Deel A - Drankautomaat)
  KoffieOpties.h/.cpp        (Deel B - Melk & suiker UC07)
  KoffieBereiding.h/.cpp     (Deel B - Koffieautomaat UC03 + UC07)
  Uitgiftevak.h/.cpp         (Deel B - Aflevervak voor klant)
stubs/
  Vak.h                      (Tijdelijke C++ stub tot Team B de echte Vak.h pusht)
tests/
  doubles/TelLeveringListener.h/.cpp
  TestSpiraalUitgifte.cpp    (Deel A - unit tests SpiraalUitgifte & BasisUitgifte)
  TestLiftUitgifte.cpp       (Deel A - unit tests LiftUitgifte)
  TestKoffieOpties.cpp       (Deel B - unit tests KoffieOpties)
  TestKoffieBereiding.cpp    (Deel B - unit tests KoffieBereiding)
  TestUitgiftevak.cpp        (Deel B - unit tests Uitgiftevak)
```

### Verwacht contract van `Vak` (Team B)
`Productuitgifte` werkt op `Vak`. Zolang Team B `Vak.h` nog niet heeft gepusht, wordt via `stubs/Vak.h` dit minimale zuivere C++-contract aangehouden:
- `bool heeftVoorraad() const`
- `const std::string &getCode() const`
- `const std::string &getProductNaam() const`
- `std::string neemVolgendProduct()` (verwijdert en retourneert oudste item uit FIFO-wachtrij)

---

## 5. Taakverdeling: Deel A & Deel B

### Stap 0 – Gedeelde Basis
- [x] `src/domain/LeveringFout.h` aanmaken met `enum class LeveringFout`
- [x] `src/domain/LeveringListener.h` aanmaken met C++ Observer-interface (`onProductGeleverd`, `onLeveringMislukt`)
- [x] `src/domain/BasisUitgifte.h` & `.cpp` aanmaken met gemeenschappelijke `Productuitgifte`-implementatie (Strategy + Template Method + Observer)
- [x] Tijdelijke `stubs/Vak.h` voorzien zolang Team B `Vak.h` nog niet gepusht heeft

---

### Deel A – Fysieke Leveringssystemen (`SpiraalUitgifte` & `LiftUitgifte`)

**Scope:** Alleen pure C++17-domeinlogica in `src/domain/` voor snoep- en drankautomaat. **Geen Qt in domeinklassen, geen UI.**

- [x] **`BasisUitgifte` implementeren (`src/domain/BasisUitgifte.h` & `.cpp`)**
  - Implementeert `Productuitgifte` (`kanLeveren`, `lever`)
  - Template-method patroon: delegeert hardwarespecifieke checks naar `controleerLevering(const Vak &vak)`
  - Registreert `m_laatsteFout`, `m_laatstGeleverdProduct`, koppelt optioneel aan `Uitgiftevak` en meldt aan `LeveringListener`
- [x] **`SpiraalUitgifte` implementeren (`src/domain/SpiraalUitgifte.h` & `.cpp`)**
  - Snoepautomaat (`UC03`): controleert spiraalblokkade (`m_spiraalGeblokkeerd`), uitgiftevakstatus en `vak.heeftVoorraad()`
- [x] **`LiftUitgifte` implementeren (`src/domain/LiftUitgifte.h` & `.cpp`)**
  - Drankautomaat (`UC03`): controleert liftblokkade (`m_liftGeblokkeerd`), koelingsstatus (`m_koelingOk`), temperatuurbereik `[m_minTemperatuurC, m_maxTemperatuurC]` met `std::isfinite`-validatie, uitgiftevakstatus en `vak.heeftVoorraad()`
- [x] **Unit tests schrijven (`tests/TestSpiraalUitgifte.cpp`, `tests/TestLiftUitgifte.cpp`)**

---

### Deel B – Koffiebereiding, Supplementen & `Uitgiftevak`

**Scope:** Alleen pure C++17-domeinlogica in `src/domain/` voor koffieautomaat (`UC03` + `UC07`) en `Uitgiftevak` (geen Qt in domein, geen UI).

- [x] **`Uitgiftevak` implementeren (`src/domain/Uitgiftevak.h` & `.cpp`)**
  - Houdt bij of er een product klaarstaat (`m_bevatProduct`, `m_vakCode`, `m_productNaam`, `m_detailMelding`)
  - `plaatsProduct(const std::string &vakCode, const std::string &naam, const std::string &detail = {})`: weigert (`false`) als er nog een niet-opgehaald product ligt
  - `neemUit()`: geeft product terug en maakt het vak weer vrij
- [x] **`KoffieOpties` implementeren (`src/domain/KoffieOpties.h` & `.cpp`)** — **UC07**
  - Keuzes voor `melkNiveau` (`0`–`2`) en `suikerNiveau` (`0`–`3`) met validatie
  - Meerprijsberekening in eurocent (`int`, nooit `double`/`float`, conform `AGENTS.md` en `Betaling.h`)
  - Omschrijving genereren op basis van de gekozen productnaam (bv. `"Cappuccino (melk: 1, suiker: 2)"`)
- [x] **`KoffieBereiding` implementeren (`src/domain/KoffieBereiding.h` & `.cpp`)** — **UC03 & UC07**
  - Erft van `BasisUitgifte`
  - Houdt ingrediëntenvoorraad bij (`waterMl`, `bonenGram`, `melkMl`, `suikerGram`) en `m_zetgroepDefect`
  - Controleert voorraad + benodigde ingrediënten voor de gekozen `KoffieOpties`
  - Verbruikt ingrediënten bij levering en zet productomschrijving inclusief supplementen klaar
  - `vulIngredienten(...)` en `voegIngredientenToe(...)` t.b.v. bijvuller (`UC08`)
- [x] **Unit tests schrijven (`tests/TestKoffieOpties.cpp`, `tests/TestKoffieBereiding.cpp`, `tests/TestUitgiftevak.cpp`)**

---

### Integratie achteraf (buiten Team C / gezamenlijk)
- [ ] Tijdelijke `stubs/Vak.h` vervangen door de echte `Vak.h` van Team B
- [ ] Via de overkoepelende `Automaat` / Qt-brug `LeveringListener` koppelen aan `FoutcodeBeheer` en UI-signals
- [ ] Build & tests draaien:
  ```sh
  cmake -S . -B build -DCMAKE_PREFIX_PATH=<path-to-Qt>/6.x/<kit>
  cmake --build build
  ctest --test-dir build --output-on-failure
  ```
