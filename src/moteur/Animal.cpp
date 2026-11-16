#include "eco/Animal.hpp"

#include "eco/Monde.hpp"

namespace eco {

Animal::Animal(Position pos, int energie) : Organisme(pos), m_energie(energie) {}

void Animal::agir(Monde& /*monde*/) {
    // TODO (A) : vieillir -> manger -> se déplacer -> se reproduire
}

int Animal::energie() const { return m_energie; }

void Animal::gagnerEnergie(int quantite) { m_energie += quantite; }

void Animal::perdreEnergie(int quantite) {
    // TODO (A) : mourir si l'énergie tombe à 0
    m_energie -= quantite;
}

} // namespace eco
