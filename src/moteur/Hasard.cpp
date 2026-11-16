#include "eco/Hasard.hpp"

namespace eco {

// TODO (B) : tout le fichier
// - définir le pointeur static instance
// - get() crée l'instance avec new au premier appel, detruire() la libère

Hasard::Hasard() {}

Hasard& Hasard::get() {
    // PROVISOIRE, à remplacer : permet juste au programme de ne pas planter
    static Hasard provisoire;
    return provisoire;
}

void Hasard::detruire() {}

void Hasard::initialiser(unsigned /*graine*/) {}

int Hasard::entier(int /*a*/, int /*b*/) { return 0; }

bool Hasard::proba(double /*p*/) { return false; }

std::mt19937& Hasard::generateur() { return m_gen; }

} // namespace eco
