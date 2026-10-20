#include "Prey.hpp"

Prey::Prey(int energy)
    : Animal("Prey", energy) {}

void Prey::graze() {
    consumeEnergy(5);
}
