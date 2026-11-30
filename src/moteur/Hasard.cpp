/**
 * @brief Implémente le générateur pseudo-aléatoire partagé du projet.
 *
 * Il permet de fixer une graine et de produire des entiers, des probabilités
 * et le moteur utilisé pour mélanger les organismes.
 */
#include "eco/Hasard.hpp"

#include <utility>

namespace eco {

// Pointeur vers l'unique instance (nullptr tant que get() n'a pas été appelé)
Hasard* Hasard::instance = nullptr;

// Graine par défaut, remplacée ensuite par initialiser(graine)
Hasard::Hasard() : m_gen(42) {}

// Crée l'instance au premier appel, puis renvoie toujours la même
Hasard& Hasard::get() {
    if (instance == nullptr) {
        instance = new Hasard();
    }
    return *instance;
}

// Libère l'instance ; un get() ultérieur en recréera une neuve
void Hasard::detruire() {
    delete instance;
    instance = nullptr;
}

// Réinitialise le générateur : même graine => même suite de tirages
void Hasard::initialiser(unsigned graine) {
    m_gen.seed(graine);
}

// Entier uniforme dans [a, b] (bornes incluses)
int Hasard::entier(int a, int b) {
    if (a > b) std::swap(a, b);  // évite un comportement indéfini
    std::uniform_int_distribution<int> distrib(a, b);
    return distrib(m_gen);
}

// Renvoie true avec la probabilité p
bool Hasard::proba(double p) {
    if (p <= 0.0) return false;  // bernoulli_distribution exige p dans [0, 1]
    if (p >= 1.0) return true;
    std::bernoulli_distribution distrib(p);
    return distrib(m_gen);
}

std::mt19937& Hasard::generateur() { return m_gen; }

} // namespace eco
