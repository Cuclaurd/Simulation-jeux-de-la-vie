#include "Animal.hpp"

Animal::Animal(std::string name, int energy)
    : m_name(std::move(name)), m_energy(energy) {}

const std::string& Animal::name() const {
    return m_name;
}

int Animal::energy() const {
    return m_energy;
}

void Animal::consumeEnergy(int amount) {
    m_energy -= amount;
    if (m_energy < 0) {
        m_energy = 0;
    }
}
