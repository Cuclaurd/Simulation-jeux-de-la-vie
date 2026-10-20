#pragma once

#include "Predator.hpp"
#include "Prey.hpp"

class Ecosystem {
public:
    Ecosystem();
    void simulateStep();

private:
    Predator m_predator;
    Prey m_prey;
};
