#include "eco/Renard.hpp"

namespace eco {

// TODO (A) : tout le fichier
// - définir le compteur static
// - le constructeur et le destructeur mettent à jour le compteur
// (l'appel à Animal(pos, energie) est obligatoire pour compiler)

Renard::Renard(Position pos, int energie) : Animal(pos, energie) {}
Renard::~Renard() {}

Espece Renard::espece() const { return Espece::RENARD; }

bool Renard::peutManger(const Organisme& /*cible*/) const { return false; }

Animal* Renard::creerPetit(Position /*pos*/) const { return nullptr; }

int Renard::effectif() { return 0; }

} // namespace eco
