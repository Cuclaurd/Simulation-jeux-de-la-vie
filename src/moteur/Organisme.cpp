#include "eco/Organisme.hpp"

namespace eco {

// TODO (A) : tout le fichier

Organisme::Organisme(Position /*pos*/) {}

Position Organisme::position() const { return {}; }
int Organisme::age() const { return 0; }
bool Organisme::estVivant() const { return false; }
void Organisme::mourir() {}
void Organisme::vieillir() {}
void Organisme::setPosition(Position /*p*/) {}

std::ostream& operator<<(std::ostream& os, const Organisme& /*o*/) {
    return os;
}

} // namespace eco
