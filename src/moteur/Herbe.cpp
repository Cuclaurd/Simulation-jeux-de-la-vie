#include "eco/Herbe.hpp"

namespace eco {

// TODO (A) : tout le fichier
// (l'appel à Organisme(pos) est obligatoire pour compiler : pas de constructeur par défaut)

Herbe::Herbe(Position pos) : Organisme(pos) {}

void Herbe::agir(Monde& /*monde*/) {}

Espece Herbe::espece() const { return Espece::HERBE; }

} // namespace eco
