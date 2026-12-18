cmake_minimum_required(VERSION 3.19)
project(vendingmachine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)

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
    src/domain/Geldbeheer.h
    src/domain/Geldbeheer.cpp
    src/domain/Wisselgeld.h
    src/domain/Wisselgeld.cpp
)
target_include_directories(domain PUBLIC interfaces src/domain)

# --- Qt-applicatie ---
qt_add_executable(vendingmachine
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    levering/Uitgiftevak.h
    levering/Uitgiftevak.cpp
    levering/KoffieOpties.h
    levering/KoffieOpties.cpp
    levering/LeveringFout.h
    levering/KoffieBereiding.h
    levering/KoffieBereiding.cpp
    stubs/Vak.h
)

target_include_directories(vendingmachine PRIVATE interfaces src/domain levering stubs)
target_link_libraries(vendingmachine PRIVATE domain Qt6::Widgets)

# --- Unit tests (Qt Test) ---
enable_testing()
add_subdirectory(tests)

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
