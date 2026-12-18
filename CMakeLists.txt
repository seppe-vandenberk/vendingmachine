cmake_minimum_required(VERSION 3.19)
project(vendingmachine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Standaard wordt enkel de app (vendingmachine) gebouwd. Zet deze opties aan
# om ook de tests of de geluiddemo te bouwen: in Qt Creator via
# Projects → Build → CMake, of met -DBOUW_TESTS=ON / -DBOUW_DEMO=ON.
option(BOUW_TESTS "Bouw ook de unit tests (Qt Test)" OFF)
option(BOUW_DEMO "Bouw ook de geluiddemo" OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

qt_standard_project_setup()

# --- Domeinlogica: puur C++ (geen Qt), gedeeld door de app en de tests ---
add_library(domain STATIC
    interfaces/Betaling.h
    interfaces/Productuitgifte.h
    interfaces/AutomaatListener.h

    # Team A – betalingen & geldbeheer
    src/domain/Munt.h
    src/domain/Biljet.h
    src/domain/BetalingControle.h
    src/domain/BetalingListener.h
    src/domain/AbstracteBetaling.h
    src/domain/AbstracteBetaling.cpp
    src/domain/ContanteBetaling.h
    src/domain/ContanteBetaling.cpp
    src/domain/Muntbetaling.h
    src/domain/Muntbetaling.cpp
    src/domain/Briefgeldbetaling.h
    src/domain/Briefgeldbetaling.cpp
    src/domain/BetaalTerminal.h
    src/domain/ContactlozeBetaling.h
    src/domain/ContactlozeBetaling.cpp
    src/domain/SimulatieTerminal.h
    src/domain/SimulatieTerminal.cpp
    src/domain/Geldbeheer.h
    src/domain/Geldbeheer.cpp
    src/domain/Wisselgeld.h
    src/domain/Wisselgeld.cpp

    # Team C – productlevering & uitgiftevak (puur C++, zonder Qt)
    src/domain/LeveringFout.h
    src/domain/LeveringListener.h
    src/domain/Uitgiftevak.h
    src/domain/Uitgiftevak.cpp
    src/domain/BasisUitgifte.h
    src/domain/BasisUitgifte.cpp
    src/domain/SpiraalUitgifte.h
    src/domain/SpiraalUitgifte.cpp
    src/domain/LiftUitgifte.h
    src/domain/LiftUitgifte.cpp
    src/domain/KoffieOpties.h
    src/domain/KoffieOpties.cpp
    src/domain/KoffieBereiding.h
    src/domain/KoffieBereiding.cpp

    # Configuratie – ontwerp van een automaat, ingesteld via de configurator
    src/configuratie/Betaalwijze.h
    src/configuratie/Leveringssysteem.h
    src/configuratie/VakOntwerp.h
    src/configuratie/VakOntwerp.cpp
    src/configuratie/AutomaatOntwerp.h
    src/configuratie/AutomaatOntwerp.cpp
    src/configuratie/Voorbeeldontwerpen.h
    src/configuratie/Voorbeeldontwerpen.cpp
)
target_include_directories(domain PUBLIC interfaces src/domain src/configuratie)
target_include_directories(domain PRIVATE stubs)

# --- Geluid: deuntjes synthetiseren, puur C++ (geen Qt) ---
add_library(audio STATIC
    src/audio/Klank.h
    src/audio/Toon.h
    src/audio/Toon.cpp
    src/audio/Ruis.h
    src/audio/Ruis.cpp
    src/audio/Trommel.h
    src/audio/Trommel.cpp
    src/audio/Deuntje.h
    src/audio/Deuntje.cpp
    src/audio/MuntDeuntje.h
    src/audio/MuntDeuntje.cpp
    src/audio/BiljetDeuntje.h
    src/audio/BiljetDeuntje.cpp
    src/audio/AkkoordDeuntje.h
    src/audio/AkkoordDeuntje.cpp
    src/audio/SuccesDeuntje.h
    src/audio/SuccesDeuntje.cpp
    src/audio/AchtergrondMuziek.h
    src/audio/AchtergrondMuziek.cpp
    src/audio/AchtergrondSpeler.h
    src/audio/GeluidSpeler.h
    src/audio/BetalingGeluiden.h
    src/audio/BetalingGeluiden.cpp
)
target_include_directories(audio PUBLIC src/audio)
target_link_libraries(audio PUBLIC domain)

# --- Geluid afspelen via Qt Multimedia (gedeeld door app en demo) ---
add_library(audio_qt STATIC
    src/audio/QtGeluidSpeler.h
    src/audio/QtGeluidSpeler.cpp
    src/audio/QtAchtergrondSpeler.h
    src/audio/QtAchtergrondSpeler.cpp
)
target_link_libraries(audio_qt PUBLIC audio Qt6::Multimedia)

# --- Demo: betaalgeluiden uitproberen (Qt Creator: kies run-target "geluiddemo") ---
if(BOUW_DEMO)
    qt_add_executable(geluiddemo
        WIN32 MACOSX_BUNDLE
        demo/main.cpp
        demo/GeluidDemoVenster.h
        demo/GeluidDemoVenster.cpp
    )
    target_link_libraries(geluiddemo PRIVATE audio_qt Qt6::Widgets)
endif()

# --- Qt-applicatie ---
qt_add_executable(vendingmachine
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    # UI – automaat (voor- en achterkant) en configurator
    ui/Bedragweergave.h
    ui/Bedragweergave.cpp
    ui/Keypad.h
    ui/Keypad.cpp
    ui/VakKnop.h
    ui/VakKnop.cpp

    # Pixel-art: productsprites en het animeerbare uitgiftevak
    ui/pixelart/Pixelsprite.h
    ui/pixelart/Pixelsprite.cpp
    ui/Productsprites.h
    ui/Productsprites.cpp
    ui/UitgifteAnimatie.h
    ui/UitgifteAnimatie.cpp
    ui/MachineVoorkant.h
    ui/MachineVoorkant.cpp
    ui/MachineAchterkant.h
    ui/MachineAchterkant.cpp
    ui/MachineView.h
    ui/MachineView.cpp
    ui/ConfiguratorPanel.h
    ui/ConfiguratorPanel.cpp
    ui/BetaalController.h
    ui/BetaalController.cpp
    ui/MuziekBediening.h
    ui/MuziekBediening.cpp
)

target_include_directories(vendingmachine PRIVATE interfaces src/domain src/configuratie ui ui/pixelart)
target_link_libraries(vendingmachine PRIVATE domain audio_qt Qt6::Widgets)

# --- Unit tests (Qt Test), enkel met BOUW_TESTS=ON ---
if(BOUW_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

include(GNUInstallDirs)
install(TARGETS vendingmachine
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET vendingmachine
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
