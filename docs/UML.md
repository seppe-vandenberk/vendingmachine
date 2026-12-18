<<<<<<< HEAD
# UML van het vendingmachine-project

Dit overzicht toont de huidige klassenarchitectuur van het project. Het
domein blijft los van Qt; de UI luistert naar domeinobjecten via observer-
interfaces.

## Overzicht van het klassendiagram

```mermaid
classDiagram
    direction TB

    namespace UI {
        class MainWindow
        class ConfiguratorPanel
        class MachineView
        class MachineVoorkant
        class MachineAchterkant
        class VakKnop
        class BetaalController
    }

    namespace Configuratie {
        class AutomaatOntwerp
        class VakOntwerp
        class Betaalwijze
        class Leveringssysteem
    }

    namespace Betaling {
        class Betaling
        class BetalingListener
        class AbstracteBetaling
        class ContanteBetaling
        class Muntbetaling
        class Briefgeldbetaling
        class ContactlozeBetaling
        class BetaalTerminal
        class SimulatieTerminal
        class Geldbeheer
        class Wisselgeld
    }

    namespace Levering {
        class Vak
        class Productuitgifte
        class BasisUitgifte
        class SpiraalUitgifte
        class LiftUitgifte
        class KoffieBereiding
        class KoffieOpties
        class Uitgiftevak
        class LeveringListener
        class LeveringFout
    }

    namespace Observer {
        class AutomaatListener
    }

    namespace Audio {
        class Deuntje
        class Klank
        class Toon
        class Ruis
        class Trommel
        class GeluidSpeler
        class QtGeluidSpeler
        class AchtergrondSpeler
        class QtAchtergrondSpeler
        class BetalingGeluiden
        class AchtergrondMuziek
    }

    MainWindow *-- "veel" AutomaatOntwerp
    MainWindow *-- "veel" MachineView
    MainWindow *-- ConfiguratorPanel
    MainWindow *-- BetaalTerminal
    MainWindow *-- BetalingGeluiden
    MainWindow *-- AchtergrondMuziek
    MainWindow *-- AchtergrondSpeler

    MachineView *-- MachineVoorkant
    MachineView *-- MachineAchterkant
    MachineView ..|> AutomaatListener
    MachineView o-- AutomaatOntwerp
    ConfiguratorPanel ..|> AutomaatListener
    ConfiguratorPanel o-- AutomaatOntwerp
    MachineVoorkant *-- "veel" VakKnop
    BetaalController o-- MachineView
    BetaalController *-- Geldbeheer
    BetaalController *-- Muntbetaling
    BetaalController *-- Briefgeldbetaling
    BetaalController *-- ContactlozeBetaling

    AutomaatOntwerp *-- "veel" VakOntwerp
    AutomaatOntwerp o-- "veel" AutomaatListener
    AutomaatOntwerp --> Leveringssysteem
    AutomaatOntwerp --> Betaalwijze

    Betaling <|.. AbstracteBetaling
    AbstracteBetaling <|-- ContanteBetaling
    ContanteBetaling <|-- Muntbetaling
    ContanteBetaling <|-- Briefgeldbetaling
    AbstracteBetaling <|-- ContactlozeBetaling
    AbstracteBetaling o-- "veel" BetalingListener
    ContanteBetaling o-- Geldbeheer
    ContactlozeBetaling o-- BetaalTerminal
    BetaalTerminal <|.. SimulatieTerminal
    Geldbeheer *-- Wisselgeld

    Productuitgifte <|.. BasisUitgifte
    BasisUitgifte <|-- SpiraalUitgifte
    BasisUitgifte <|-- LiftUitgifte
    BasisUitgifte <|-- KoffieBereiding
    BasisUitgifte o-- "veel" LeveringListener
    BasisUitgifte o-- Uitgiftevak
    KoffieBereiding *-- KoffieOpties
    Productuitgifte ..> Vak
    Uitgiftevak ..> Vak
    BasisUitgifte ..> LeveringFout

    BetalingGeluiden ..|> BetalingListener
    BetalingGeluiden o-- GeluidSpeler
    GeluidSpeler <|.. QtGeluidSpeler
    AchtergrondSpeler <|.. QtAchtergrondSpeler
    AchtergrondMuziek --|> Deuntje
    Deuntje o-- "veel" Klank
    Klank <|-- Toon
    Klank <|-- Ruis
    Klank <|-- Trommel
```

## Belangrijkste relaties

- **Strategy:** `Betaling` heeft munten, biljetten en contactloos als
  verwisselbare betaalstrategieën. `Productuitgifte` heeft spiraal, lift en
  koffiebereiding als leveringsstrategieën.
- **Observer:** `AutomaatOntwerp` verwittigt `AutomaatListener`-implementaties
  zoals `MachineView` en `ConfiguratorPanel`. Betalingen verwittigen
  `BetalingListener`; leveringen verwittigen `LeveringListener`.
- **Compositie:** `MainWindow` bezit de ontwerpen en views;
  `AutomaatOntwerp` bezit de vakontwerpen; `BetaalController` bezit het
  geldbeheer en de betaalobjecten.
- **Interfaces en implementaties:** domeininterfaces kennen geen Qt.
  `QtGeluidSpeler` en `QtAchtergrondSpeler` zijn de Qt-adapters voor de
  respectievelijke audiointerfaces.
- **Configuratie:** `Leveringssysteem` en `Betaalwijze` bepalen welke concrete
  strategieën voor een automaat gekozen worden. `KoffieOpties` zijn alleen
  relevant bij een koffie/bereidingslevering.

## Legenda

- `*--` = compositie / eigenaar
- `o--` = aggregatie / referentie naar object zonder eigenaarschap
- `<|--` = overerving
- `..|>` = implementatie van een interface
- `-->` / `..>` = gebruiksrelatie
=======
# UML van het vendingmachine-project

Dit overzicht toont de huidige klassenarchitectuur van het project. Het
domein blijft los van Qt; de UI luistert naar domeinobjecten via observer-
interfaces.

![UML-klassendiagram van het vendingmachine-project](UML.svg)

## Overzicht van het klassendiagram

```mermaid
classDiagram
    direction TB

    namespace UI {
        class MainWindow
        class ConfiguratorPanel
        class MachineView
        class MachineVoorkant
        class MachineAchterkant
        class VakKnop
        class BetaalController
    }

    namespace Configuratie {
        class AutomaatOntwerp
        class VakOntwerp
        class Betaalwijze
        class Leveringssysteem
    }

    namespace Betaling {
        class Betaling
        class BetalingListener
        class AbstracteBetaling
        class ContanteBetaling
        class Muntbetaling
        class Briefgeldbetaling
        class ContactlozeBetaling
        class BetaalTerminal
        class SimulatieTerminal
        class Geldbeheer
        class Wisselgeld
    }

    namespace Levering {
        class Vak
        class Productuitgifte
        class BasisUitgifte
        class SpiraalUitgifte
        class LiftUitgifte
        class KoffieBereiding
        class KoffieOpties
        class Uitgiftevak
        class LeveringListener
        class LeveringFout
    }

    namespace Observer {
        class AutomaatListener
    }

    namespace Audio {
        class Deuntje
        class Klank
        class Toon
        class Ruis
        class Trommel
        class GeluidSpeler
        class QtGeluidSpeler
        class AchtergrondSpeler
        class QtAchtergrondSpeler
        class BetalingGeluiden
        class AchtergrondMuziek
    }

    MainWindow *-- "veel" AutomaatOntwerp
    MainWindow *-- "veel" MachineView
    MainWindow *-- ConfiguratorPanel
    MainWindow *-- BetaalTerminal
    MainWindow *-- BetalingGeluiden
    MainWindow *-- AchtergrondMuziek
    MainWindow *-- AchtergrondSpeler

    MachineView *-- MachineVoorkant
    MachineView *-- MachineAchterkant
    MachineView ..|> AutomaatListener
    MachineView o-- AutomaatOntwerp
    ConfiguratorPanel ..|> AutomaatListener
    ConfiguratorPanel o-- AutomaatOntwerp
    MachineVoorkant *-- "veel" VakKnop
    BetaalController o-- MachineView
    BetaalController *-- Geldbeheer
    BetaalController *-- Muntbetaling
    BetaalController *-- Briefgeldbetaling
    BetaalController *-- ContactlozeBetaling

    AutomaatOntwerp *-- "veel" VakOntwerp
    AutomaatOntwerp o-- "veel" AutomaatListener
    AutomaatOntwerp --> Leveringssysteem
    AutomaatOntwerp --> Betaalwijze

    Betaling <|.. AbstracteBetaling
    AbstracteBetaling <|-- ContanteBetaling
    ContanteBetaling <|-- Muntbetaling
    ContanteBetaling <|-- Briefgeldbetaling
    AbstracteBetaling <|-- ContactlozeBetaling
    AbstracteBetaling o-- "veel" BetalingListener
    ContanteBetaling o-- Geldbeheer
    ContactlozeBetaling o-- BetaalTerminal
    BetaalTerminal <|.. SimulatieTerminal
    Geldbeheer *-- Wisselgeld

    Productuitgifte <|.. BasisUitgifte
    BasisUitgifte <|-- SpiraalUitgifte
    BasisUitgifte <|-- LiftUitgifte
    BasisUitgifte <|-- KoffieBereiding
    BasisUitgifte o-- "veel" LeveringListener
    BasisUitgifte o-- Uitgiftevak
    KoffieBereiding *-- KoffieOpties
    Productuitgifte ..> Vak
    Uitgiftevak ..> Vak
    BasisUitgifte ..> LeveringFout

    BetalingGeluiden ..|> BetalingListener
    BetalingGeluiden o-- GeluidSpeler
    GeluidSpeler <|.. QtGeluidSpeler
    AchtergrondSpeler <|.. QtAchtergrondSpeler
    AchtergrondMuziek --|> Deuntje
    Deuntje o-- "veel" Klank
    Klank <|-- Toon
    Klank <|-- Ruis
    Klank <|-- Trommel
```

## Belangrijkste relaties

- **Strategy:** `Betaling` heeft munten, biljetten en contactloos als
  verwisselbare betaalstrategieën. `Productuitgifte` heeft spiraal, lift en
  koffiebereiding als leveringsstrategieën.
- **Observer:** `AutomaatOntwerp` verwittigt `AutomaatListener`-implementaties
  zoals `MachineView` en `ConfiguratorPanel`. Betalingen verwittigen
  `BetalingListener`; leveringen verwittigen `LeveringListener`.
- **Compositie:** `MainWindow` bezit de ontwerpen en views;
  `AutomaatOntwerp` bezit de vakontwerpen; `BetaalController` bezit het
  geldbeheer en de betaalobjecten.
- **Interfaces en implementaties:** domeininterfaces kennen geen Qt.
  `QtGeluidSpeler` en `QtAchtergrondSpeler` zijn de Qt-adapters voor de
  respectievelijke audiointerfaces.
- **Configuratie:** `Leveringssysteem` en `Betaalwijze` bepalen welke concrete
  strategieën voor een automaat gekozen worden. `KoffieOpties` zijn alleen
  relevant bij een koffie/bereidingslevering.

## Legenda

- `*--` = compositie / eigenaar
- `o--` = aggregatie / referentie naar object zonder eigenaarschap
- `<|--` = overerving
- `..|>` = implementatie van een interface
- `-->` / `..>` = gebruiksrelatie
>>>>>>> fa74fc8a9c5319389086be8cb79df9a80262f7cf
