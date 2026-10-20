cmake_minimum_required(VERSION 3.16)
project(PredatorPreyEcosystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ecosystem
    src/main.cpp
    src/Animal.cpp
    src/Ecosystem.cpp
    src/Predator.cpp
    src/Prey.cpp
)

target_include_directories(ecosystem PRIVATE include)
