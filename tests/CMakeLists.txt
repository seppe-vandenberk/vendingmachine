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
voeg_test_toe(TestSimulatieTerminal)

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

# Geluid
voeg_test_toe(TestDeuntjes)
target_link_libraries(TestDeuntjes PRIVATE audio)
voeg_test_toe(TestBetalingGeluiden
    doubles/NepGeluidSpeler.h doubles/NepGeluidSpeler.cpp
    doubles/NepTerminal.h doubles/NepTerminal.cpp
)
target_link_libraries(TestBetalingGeluiden PRIVATE audio)

# UI – betaalzone gekoppeld aan echte betalingen met geluid
find_package(Qt6 REQUIRED COMPONENTS Widgets)
voeg_test_toe(TestBetaalController
    doubles/NepGeluidSpeler.h doubles/NepGeluidSpeler.cpp
    doubles/NepTerminal.h doubles/NepTerminal.cpp
    ../ui/BetaalController.h ../ui/BetaalController.cpp
    ../ui/MachineView.h ../ui/MachineView.cpp
    ../ui/MachineVoorkant.h ../ui/MachineVoorkant.cpp
    ../ui/MachineAchterkant.h ../ui/MachineAchterkant.cpp
    ../ui/Keypad.h ../ui/Keypad.cpp
    ../ui/VakKnop.h ../ui/VakKnop.cpp
    ../ui/Bedragweergave.h ../ui/Bedragweergave.cpp
    ../ui/pixelart/Pixelsprite.h ../ui/pixelart/Pixelsprite.cpp
    ../ui/Productsprites.h ../ui/Productsprites.cpp
    ../ui/UitgifteAnimatie.h ../ui/UitgifteAnimatie.cpp
)
target_link_libraries(TestBetaalController PRIVATE audio Qt6::Widgets)
target_include_directories(TestBetaalController PRIVATE
    ${CMAKE_SOURCE_DIR}/ui
    ${CMAKE_SOURCE_DIR}/ui/pixelart
    ${CMAKE_SOURCE_DIR}/src/configuratie)
set_tests_properties(TestBetaalController PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# UI – vinkje en intensiteitsslider van de achtergrondmuziek
voeg_test_toe(TestMuziekBediening
    doubles/NepAchtergrondSpeler.h doubles/NepAchtergrondSpeler.cpp
    ../ui/MuziekBediening.h ../ui/MuziekBediening.cpp
)
target_link_libraries(TestMuziekBediening PRIVATE audio Qt6::Widgets)
target_include_directories(TestMuziekBediening PRIVATE ${CMAKE_SOURCE_DIR}/ui)
set_tests_properties(TestMuziekBediening PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# Team C – productlevering & uitgiftevak
voeg_test_toe(TestSpiraalUitgifte
    doubles/TelLeveringListener.h
    doubles/TelLeveringListener.cpp
)
voeg_test_toe(TestLiftUitgifte
    doubles/TelLeveringListener.h
    doubles/TelLeveringListener.cpp
)
voeg_test_toe(TestKoffieOpties)
voeg_test_toe(TestKoffieBereiding
    doubles/TelLeveringListener.h
    doubles/TelLeveringListener.cpp
)
voeg_test_toe(TestUitgiftevak)

# UI – pixel-art van de producten
voeg_test_toe(TestProductsprites ../ui/pixelart/Pixelsprite.h ../ui/pixelart/Pixelsprite.cpp
    ../ui/Productsprites.h ../ui/Productsprites.cpp
)
target_link_libraries(TestProductsprites PRIVATE Qt6::Gui)
target_include_directories(TestProductsprites PRIVATE ${CMAKE_SOURCE_DIR}/ui/pixelart ${CMAKE_SOURCE_DIR}/ui)
