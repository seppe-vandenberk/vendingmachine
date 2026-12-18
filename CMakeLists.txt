cmake_minimum_required(VERSION 3.19)
project(vendingmachine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)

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
target_link_libraries(vendingmachine PRIVATE Qt6::Widgets)

enable_testing()

qt_add_executable(test_koffie_uitgiftevak
    tests/test_koffie_uitgiftevak.cpp
    levering/Uitgiftevak.h
    levering/Uitgiftevak.cpp
    levering/KoffieOpties.h
    levering/KoffieOpties.cpp
    levering/LeveringFout.h
    levering/KoffieBereiding.h
    levering/KoffieBereiding.cpp
)

target_include_directories(test_koffie_uitgiftevak PRIVATE
    interfaces
    levering
    stubs
)
target_link_libraries(test_koffie_uitgiftevak PRIVATE
    Qt6::Test
)

add_test(NAME test_koffie_uitgiftevak
    COMMAND test_koffie_uitgiftevak
)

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
