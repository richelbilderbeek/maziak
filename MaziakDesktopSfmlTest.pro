# Tests the desktop version of the game

include(MaziakConsole.pri)
include(MaziakDesktopSfml.pri)

SOURCES += sfmlmaziakapp_test.cpp

CONFIG += c++20
QMAKE_CXXFLAGS += -std=c++20

# High warning levels
# SFML does not go well with -Weffc++
QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror

# Debug and release mode
CONFIG += debug_and_release

# In release mode, define NDEBUG
CONFIG(release, debug|release) {
  DEFINES += NDEBUG
}

# In debug mode, turn on UBSAN
!win32 {
  CONFIG(debug, debug|release) {
    QMAKE_CXXFLAGS += -fsanitize=undefined
    QMAKE_LFLAGS += -fsanitize=undefined
  }
}

# Qt is not used, only its build system
CONFIG -= qt

# SFML 3, see scripts/install_sfml.sh.
# If SFML is not installed in a default folder, such as on Windows,
# set the environment variable SFML_DIR to the folder it is installed to
SFML_FOLDER = $$(SFML_DIR)
!isEmpty(SFML_FOLDER) {
  INCLUDEPATH += $$SFML_FOLDER/include
  LIBS += -L$$SFML_FOLDER/lib
  !win32: QMAKE_RPATHDIR += $$SFML_FOLDER/lib
}
LIBS += -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system

# Boost.Test
LIBS += -lboost_unit_test_framework
