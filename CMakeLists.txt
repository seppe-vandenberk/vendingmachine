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
    ui/MachineView.h
    ui/MachineView.cpp
)

target_include_directories(vendingmachine PRIVATE interfaces ui)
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
