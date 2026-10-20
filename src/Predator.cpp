#include "Predator.hpp"

Predator::Predator(int energy)
    : Animal("Predator", energy) {}

void Predator::hunt() {
    consumeEnergy(10);
}
