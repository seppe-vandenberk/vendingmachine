# Productlevering (Team C) – Architectuur, UML & Taakverdeling

Dit document beschrijft het volledige ontwerp, de benodigde C++-klassen, de UML-diagrammen en de taakverdeling in **Deel A** en **Deel B** voor **Team C (Productlevering)**.

> **Belangrijk – Geen UI in Team C:** Team C implementeert **uitsluitend domein- en leveringslogica (geen UI/widgets)**. Alle leveringssystemen implementeren de interface [`Productuitgifte`](../interfaces/Productuitgifte.h) en werken met **Qt signals & slots**, zodat een overkoepelende interface/controller en de UI later zonder aanpassingen kunnen worden gekoppeld.

---

## 1. Scope & Use Cases

- **UC03 – Product ontvangen:** Het gekozen product vrijgeven afhankelijk van het automaattype:
  - **Snoepautomaat** → `SpiraalUitgifte`
  - **Drankautomaat** → `LiftUitgifte`
  - **Koffieautomaat** → `KoffieBereiding`
- **UC07 – Melk & suiker bij de koffie:** Supplementen kiezen en verwerken tijdens bereiding en prijsberekening.
- **UC08 (koppeling) – FIFO-voorraad:** Bij levering wordt altijd het oudste product vooraan uit het `Vak` gehaald.
- **FR1:** `kanLeveren(const Vak &vak)` controleert vóór levering of voorraad en hardwarestatus in orde zijn.
- **FR3 / UC11:** Als `lever(Vak &vak)` `false` teruggeeft, wordt de concrete `LeveringFout` vastgelegd en via een signal (`leveringMislukt`) gemeld, zodat de aanroeper dit kan doorgeven aan `FoutcodeBeheer`.

---

## 2. UML Klassendiagram

```mermaid
classDiagram
    class QObject {
        <<Qt>>
    }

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

    class BasisUitgifte {
        <<abstract>>
        -bool m_uitgiftevakVol
        -LeveringFout m_laatsteFout
        +kanLeveren(const Vak& vak) bool
        +lever(Vak& vak) bool
        +getLaatsteFout() LeveringFout
        +isUitgiftevakVol() bool
        +setUitgiftevakVol(bool vol) void
        #controleerLevering(const Vak& vak) LeveringFout*
        #haalProductOp(Vak& vak) QString
        +productGeleverd(QString vakCode, QString productNaam) signal
        +leveringMislukt(LeveringFout fout, QString omschrijving) signal
    }

    class SpiraalUitgifte {
        -bool m_spiraalGeblokkeerd
        +SpiraalUitgifte(QObject* parent = nullptr)
        +isSpiraalGeblokkeerd() bool
        +setSpiraalGeblokkeerd(bool geblokkeerd) void
        #controleerLevering(const Vak& vak) LeveringFout
        +spiraalStatusGewijzigd(bool geblokkeerd) signal
    }

    class LiftUitgifte {
        -bool m_liftGeblokkeerd
        -bool m_koelingOk
        -double m_temperatuurC
        -double m_maxTemperatuurC
        +LiftUitgifte(double maxTempC = 8.0, QObject* parent = nullptr)
        +isLiftGeblokkeerd() bool
        +isKoelingOk() bool
        +getTemperatuur() double
        +setLiftGeblokkeerd(bool geblokkeerd) void
        +setKoelingOk(bool ok) void
        +setTemperatuur(double tempC) void
        #controleerLevering(const Vak& vak) LeveringFout
        +koelingStatusGewijzigd(bool ok, double temperatuurC) signal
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
        +KoffieBereiding(QObject* parent = nullptr)
        +setOpties(const KoffieOpties& opties) void
        +getOpties() KoffieOpties
        +vulIngredienten(int waterMl, int bonenG, int melkMl, int suikerG) void
        +setZetgroepDefect(bool defect) void
        #controleerLevering(const Vak& vak) LeveringFout
        #haalProductOp(Vak& vak) QString
        +koffieBereid(QString productNaam, KoffieOpties opties) signal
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
        +vakStatusGewijzigd(bool bevatProduct, QString productNaam) signal
    }

    class Vak {
        <<Team B - extern>>
        +getCode() QString
        +getProductNaam() QString
        +heeftVoorraad() bool
        +neemVolgendProduct() QString
    }

    class FoutcodeBeheer {
        <<extern / koppeling via signal>>
        +registreerFout(LeveringFout fout, const QString& context) void
    }

    QObject <|-- BasisUitgifte
    Productuitgifte <|.. BasisUitgifte
    BasisUitgifte <|-- SpiraalUitgifte
    BasisUitgifte <|-- LiftUitgifte
    BasisUitgifte <|-- KoffieBereiding
    QObject <|-- Uitgiftevak

    KoffieBereiding *-- KoffieOpties : gebruikt voor UC07
    BasisUitgifte ..> LeveringFout
    BasisUitgifte ..> Vak : gebruikt
    BasisUitgifte ..> Uitgiftevak : via signal productGeleverd
    BasisUitgifte ..> FoutcodeBeheer : via signal leveringMislukt
```

---

## 3. UML Sequentiediagram (UC03 & Signal-integratie)

```mermaid
sequenceDiagram
    participant Interface as Integratie-interface / Automaat
    participant Uitgifte as Productuitgifte (Deel A / B)
    participant Vak as Vak (FIFO)
    participant Uitgiftevak as Uitgiftevak (signal-slot)
    participant FoutLog as FoutcodeBeheer (signal-slot)

    Interface->>Uitgifte: kanLeveren(vak)
    Uitgifte->>Vak: heeftVoorraad()
    Vak-->>Uitgifte: true
    Uitgifte-->>Interface: true

    Interface->>Uitgifte: lever(vak)
    alt Hardware en voorraad OK
        Uitgifte->>Vak: neemVolgendProduct()
        Vak-->>Uitgifte: productNaam
        Uitgifte-->>Uitgiftevak: emit productGeleverd(vakCode, productNaam)
        Uitgiftevak-->>Uitgifte: emit vakStatusGewijzigd(true, ...)
        Uitgifte-->>Interface: true
    else Fout (spiraal geblokkeerd / koeling defect / ingredient op)
        Uitgifte-->>FoutLog: emit leveringMislukt(fout, omschrijving)
        Uitgifte-->>Interface: false
    end
```

---

## 4. Overzicht van Alle Klassen & Bestanden

Geen UI-bestanden in Team C; alles zit zuiver in domeinlogica + unit tests:

```text
interfaces/
  Productuitgifte.h          (reeds aanwezig - vast contract)
levering/
  LeveringFout.h             (Stap 0 - gedeelde fout-enum + omschrijving)
  BasisUitgifte.h/.cpp       (Deel A - gedeelde QObject + Productuitgifte basisklasse met signals)
  SpiraalUitgifte.h/.cpp     (Deel A - Snoepautomaat)
  LiftUitgifte.h/.cpp        (Deel A - Drankautomaat)
  KoffieOpties.h/.cpp        (Deel B - Melk & suiker UC07)
  KoffieBereiding.h/.cpp     (Deel B - Koffieautomaat UC03 + UC07)
  Uitgiftevak.h/.cpp         (Deel B - Aflevervak met signals/slots)
stubs/
  Vak.h                      (Tijdelijke test/compile-stub tot Team B de echte Vak.h pusht)
tests/
  test_fysieke_levering.cpp  (Deel A - QtTest unit tests voor SpiraalUitgifte & LiftUitgifte)
  test_koffie_uitgiftevak.cpp (Deel B - QtTest unit tests voor KoffieBereiding, KoffieOpties & Uitgiftevak)
```

### Verwacht contract van `Vak` (Team B)
`Productuitgifte` werkt op `Vak`. Zolang Team B `Vak.h` nog niet heeft gepusht, wordt via `stubs/Vak.h` dit minimale contract aangehouden:
- `bool heeftVoorraad() const`
- `QString getCode() const`
- `QString getProductNaam() const`
- `QString neemVolgendProduct()` (verwijdert en retourneert oudste item uit FIFO-wachtrij)

---

## 5. Taakverdeling: Deel A & Deel B

### Stap 0 – Gedeelde Basis
- [ ] `levering/LeveringFout.h` aanmaken met `enum class LeveringFout` en `leveringFoutNaarTekst(...)`
- [ ] `levering/BasisUitgifte.h` & `.cpp` aanmaken met gemeenschappelijke `Productuitgifte`-implementatie, `QObject` signals (`productGeleverd`, `leveringMislukt`) en slot (`setUitgiftevakVol`)
- [ ] Tijdelijke `stubs/Vak.h` voorzien zolang Team B `Vak.h` nog niet gepusht heeft

---

### Deel A – Fysieke Leveringssystemen (`SpiraalUitgifte` & `LiftUitgifte`)

**Scope:** Alleen C++-domeinlogica en Qt signals/slots voor snoep- en drankautomaat. **Geen UI.**

- [ ] **`BasisUitgifte` implementeren (`levering/BasisUitgifte.h` & `.cpp`)**
  - Erft van `QObject` en `Productuitgifte`
  - Template-method patroon: `kanLeveren` en `lever` delegeren specifieke checks naar `controleerLevering(const Vak &vak)`
  - Emits `productGeleverd(vakCode, productNaam)` bij succes en `leveringMislukt(fout, omschrijving)` bij fout
- [ ] **`SpiraalUitgifte` implementeren (`levering/SpiraalUitgifte.h` & `.cpp`)**
  - Snoepautomaat (`UC03`): controleert spiraalblokkade (`m_spiraalGeblokkeerd`), uitgiftevakstatus en `vak.heeftVoorraad()`
  - Slot `setSpiraalGeblokkeerd(bool)` + signal `spiraalStatusGewijzigd(bool)`
- [ ] **`LiftUitgifte` implementeren (`levering/LiftUitgifte.h` & `.cpp`)**
  - Drankautomaat (`UC03`): controleert liftblokkade (`m_liftGeblokkeerd`), koelingsstatus (`m_koelingOk`), temperatuur (`m_temperatuurC <= m_maxTemperatuurC`), uitgiftevakstatus en `vak.heeftVoorraad()`
  - Slots `setLiftGeblokkeerd(bool)`, `setKoelingOk(bool)`, `setTemperatuur(double)` + signal `koelingStatusGewijzigd(bool, double)`
- [ ] **Unit tests schrijven (`tests/test_fysieke_levering.cpp`)**
  - Tests voor `SpiraalUitgifte`: succesvolle FIFO-levering, leeg vak, geblokkeerde spiraal (voorraad blijft intact), vol uitgiftevak, en signal-emissie (`QSignalSpy`)
  - Tests voor `LiftUitgifte`: succesvolle levering, defecte koeling, te hoge temperatuur, geblokkeerde lift, en signal-emissie

---

### Deel B – Koffiebereiding, Supplementen & `Uitgiftevak`

**Scope:** Alleen C++-domeinlogica en Qt signals/slots voor koffieautomaat (`UC03` + `UC07`) en `Uitgiftevak`. **Geen UI.**

- [ ] **`Uitgiftevak` implementeren (`levering/Uitgiftevak.h` & `.cpp`)**
  - Erft van `QObject`
  - Houdt bij of er een product klaarstaat (`m_bevatProduct`, `m_productNaam`, `m_detailMelding`)
  - Slot `plaatsProduct(const QString &vakCode, const QString &naam)`: kan direct op `BasisUitgifte::productGeleverd` worden aangesloten; emitteert `vakStatusGewijzigd(bool, const QString &)` (en `volStatusGewijzigd(bool)` richting `BasisUitgifte::setUitgiftevakVol`)
  - Slot `neemUit()`: geeft product vrij en reset het uitgiftevak
- [ ] **`KoffieOpties` implementeren (`levering/KoffieOpties.h` & `.cpp`)** — **UC07**
  - Keuzes voor `melkNiveau` (bv. `0`–`2`) en `suikerNiveau` (bv. `0`–`3`)
  - Meerprijsberekening in eurocent (`int`, conform `Betaling.h`)
  - Omschrijving genereren (bv. `"Espresso (melk: 1, suiker: 2)"`)
- [ ] **`KoffieBereiding` implementeren (`levering/KoffieBereiding.h` & `.cpp`)** — **UC03 & UC07**
  - Erft bij voorkeur van `BasisUitgifte` (of direct `QObject` + `Productuitgifte`)
  - Houdt ingrediëntenvoorraad bij (`waterMl`, `bonenGram`, `melkMl`, `suikerGram`) en `m_zetgroepDefect`
  - Controleert voorraad + benodigde ingrediënten voor de gekozen `KoffieOpties`
  - Verbruikt ingrediënten bij `lever(Vak &vak)`, werkt omschrijving bij en emitteert `koffieBereid` / `productGeleverd`
  - Slot `vulIngredienten(...)` t.b.v. bijvuller (`UC08`)
- [ ] **Unit tests schrijven (`tests/test_koffie_uitgiftevak.cpp`)**
  - Tests voor `Uitgiftevak`: plaatsen, weigeren indien vol, uitnemen, signals
  - Tests voor `KoffieOpties`: meerprijsberekening en omschrijving
  - Tests voor `KoffieBereiding`: bereiding met melk & suiker, `IngredientOp`, `BereidingMislukt`, signal-emissie (`QSignalSpy`)

---

### Integratie achteraf (buiten Team C / gezamenlijk)
- [ ] Tijdelijke `stubs/Vak.h` vervangen door de echte `Vak.h` van Team B
- [ ] Via de overkoepelende interface/controller `SpiraalUitgifte`, `LiftUitgifte` en `KoffieBereiding` koppelen aan `Uitgiftevak`, `FoutcodeBeheer` en UI via Qt signals & slots
- [ ] Build & tests draaien:
  ```sh
  cmake -S . -B build -DCMAKE_PREFIX_PATH=<path-to-Qt>/6.x/<kit>
  cmake --build build
  ctest --test-dir build --output-on-failure
  ```
