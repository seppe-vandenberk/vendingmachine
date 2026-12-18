cmake_minimum_required(VERSION 3.19)
project(vendingmachine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(vendingmachine
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    interfaces/Betaling.h
    interfaces/Productuitgifte.h
    interfaces/AutomaatListener.h
    src/domain/Munt.h
    src/domain/Wisselgeld.h
    src/domain/Wisselgeld.cpp
    src/domain/Geldbeheer.h
    src/domain/Geldbeheer.cpp
    src/domain/Muntbetaling.h
    src/domain/Muntbetaling.cpp
    src/configuratie/Betaalwijze.h
    src/configuratie/Leveringssysteem.h
    src/configuratie/VakOntwerp.h
    src/configuratie/VakOntwerp.cpp
    src/configuratie/AutomaatOntwerp.h
    src/configuratie/AutomaatOntwerp.cpp
    src/configuratie/Voorbeeldontwerpen.h
    src/configuratie/Voorbeeldontwerpen.cpp
    ui/Bedragweergave.h
    ui/Bedragweergave.cpp
    ui/Keypad.h
    ui/Keypad.cpp
    ui/VakKnop.h
    ui/VakKnop.cpp
    ui/MachineVoorkant.h
    ui/MachineVoorkant.cpp
    ui/MachineAchterkant.h
    ui/MachineAchterkant.cpp
    ui/MachineView.h
    ui/MachineView.cpp
    ui/ConfiguratorPanel.h
    ui/ConfiguratorPanel.cpp
)

target_include_directories(vendingmachine PRIVATE interfaces src/domain src/configuratie ui)
target_link_libraries(vendingmachine PRIVATE Qt6::Widgets)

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
