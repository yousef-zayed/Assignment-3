cmake_minimum_required(VERSION 3.16)

project(GUI VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

file(GLOB GAME_SOURCES CONFIGURE_DEPENDS src/*.cpp)
file(GLOB GAME_HEADERS CONFIGURE_DEPENDS include/*.h include/*.hpp)

# Safety net: never compile a console main() from src/
list(FILTER GAME_SOURCES EXCLUDE REGEX ".*/main\\.cpp$")

qt_add_executable(GUI
    MANUAL_FINALIZATION
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    ${GAME_SOURCES}
    ${GAME_HEADERS}
)

target_compile_definitions(GUI PRIVATE GUI_BUILD)
target_include_directories(GUI PRIVATE include ${CMAKE_SOURCE_DIR})
target_link_libraries(GUI PRIVATE Qt6::Widgets)

# Word Tic-Tac-Toe reads dic.txt from the working directory
if(EXISTS ${CMAKE_SOURCE_DIR}/dic.txt)
    add_custom_command(TARGET GUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${CMAKE_SOURCE_DIR}/dic.txt $<TARGET_FILE_DIR:GUI>/dic.txt)
endif()

set_target_properties(GUI PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS GUI
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(GUI)