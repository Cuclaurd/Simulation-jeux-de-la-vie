#pragma once

#include "Animal.hpp"

class Prey : public Animal {
public:
    explicit Prey(int energy = 80);
    void graze();
};
