#pragma once

#include "Animal.hpp"

class Predator : public Animal {
public:
    explicit Predator(int energy = 100);
    void hunt();
};
