# Unit tests met Qt Test.
# Eén testklasse per domeinklasse, elk in een eigen bestand en een eigen
# testprogramma. Uitvoeren: Qt Creator → Tools → Tests → Run All, of `ctest`.

find_package(Qt6 REQUIRED COMPONENTS Test)

# voeg_test_toe(<TestKlasse> [extra bronbestanden...])
function(voeg_test_toe naam)
    add_executable(${naam} ${naam}.cpp ${ARGN})
    target_link_libraries(${naam} PRIVATE domain Qt6::Test)
    target_include_directories(${naam} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/doubles
        ${CMAKE_SOURCE_DIR}/interfaces
        ${CMAKE_SOURCE_DIR}/levering
        ${CMAKE_SOURCE_DIR}/stubs
    )
    add_test(NAME ${naam} COMMAND ${naam})
endfunction()

# Team A – betalingen & geldbeheer
voeg_test_toe(TestWisselgeld)
voeg_test_toe(TestGeldbeheer)
voeg_test_toe(TestMuntbetaling)
voeg_test_toe(TestBriefgeldbetaling)
voeg_test_toe(TestContactlozeBetaling doubles/NepTerminal.h doubles/NepTerminal.cpp)

# Configuratie – ontwerp van een automaat (configurator)
voeg_test_toe(TestVakOntwerp)
voeg_test_toe(TestAutomaatOntwerp
    doubles/TelListener.h
    doubles/TelListener.cpp
    doubles/AfmeldendeListener.h
    doubles/AfmeldendeListener.cpp
)

# UI – notatie van bedragen
voeg_test_toe(TestBedragweergave ../ui/Bedragweergave.h ../ui/Bedragweergave.cpp)
target_include_directories(TestBedragweergave PRIVATE ${CMAKE_SOURCE_DIR}/ui)

# Team C – koffiebereiding en uitgiftevak
voeg_test_toe(test_koffie_uitgiftevak
    ../levering/Uitgiftevak.h
    ../levering/Uitgiftevak.cpp
    ../levering/KoffieOpties.h
    ../levering/KoffieOpties.cpp
    ../levering/LeveringFout.h
    ../levering/KoffieBereiding.h
    ../levering/KoffieBereiding.cpp
)
