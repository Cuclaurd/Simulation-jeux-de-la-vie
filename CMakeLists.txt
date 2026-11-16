cmake_minimum_required(VERSION 3.10)
project(EcoSim CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")

# Moteur de simulation -> bibliothèque statique libecosim
file(GLOB MOTEUR CONFIGURE_DEPENDS src/moteur/*.cpp)
add_library(ecosim STATIC ${MOTEUR})
target_include_directories(ecosim PUBLIC include)

# Version terminal (toujours compilée)
add_executable(ecosim_terminal apps/main_terminal.cpp src/affichage/AfficheurTerminal.cpp)
target_link_libraries(ecosim_terminal ecosim)

# Version SFML (seulement si SFML est installé : sudo apt install libsfml-dev)
find_package(SFML 2.5 QUIET COMPONENTS graphics window system)
if(SFML_FOUND)
  add_executable(ecosim_sfml apps/main_sfml.cpp src/affichage/AfficheurSFML.cpp)
  target_link_libraries(ecosim_sfml ecosim sfml-graphics sfml-window sfml-system)
else()
  message(STATUS "SFML introuvable : ecosim_sfml ne sera pas compilé")
endif()

# Tests unitaires (assert)
add_executable(tests tests/tests.cpp)
target_link_libraries(tests ecosim)
