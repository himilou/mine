cmake_minimum_required(VERSION 3.19)
project(QtMine LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(QtMine
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    cellbutton.h cellbutton.cpp
)

qt_add_resources(QtMine "resource"
    PREFIX "/icons"
    BASE "${MINESWEEPER_ICONS_DIR}"
    FILES
        "${MINESWEEPER_ICONS_DIR}/flag.png"
        "${MINESWEEPER_ICONS_DIR}/mine.png"
        "${MINESWEEPER_ICONS_DIR}/mine_wrong.png"
)

target_link_libraries(QtMine
    PRIVATE
        Qt::Core
        Qt::Widgets
        engine
)

include(GNUInstallDirs)

install(TARGETS QtMine
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET QtMine
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
