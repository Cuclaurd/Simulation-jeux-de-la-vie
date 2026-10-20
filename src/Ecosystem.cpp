#include "Ecosystem.hpp"

Ecosystem::Ecosystem() = default;

void Ecosystem::simulateStep() {
    m_predator.hunt();
    m_prey.graze();
}
