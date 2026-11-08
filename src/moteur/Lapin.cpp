#include "eco/Lapin.hpp"

namespace eco {

// TODO (A) : tout le fichier
// - définir le compteur static
// - le constructeur et le destructeur mettent à jour le compteur
// (l'appel à Animal(pos, energie) est obligatoire pour compiler)

Lapin::Lapin(Position pos, int energie) : Animal(pos, energie) {}
Lapin::~Lapin() {}

Espece Lapin::espece() const { return Espece::LAPIN; }

bool Lapin::peutManger(const Organisme& /*cible*/) const { return false; }

Animal* Lapin::creerPetit(Position /*pos*/) const { return nullptr; }

int Lapin::effectif() { return 0; }

} // namespace eco
