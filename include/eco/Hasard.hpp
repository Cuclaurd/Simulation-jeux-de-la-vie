#pragma once

#include <random>

namespace eco {

// Unique générateur aléatoire du programme (singleton).
// Même graine => même simulation.
// Responsable : B
class Hasard {
public:
    static Hasard& get();
    static void detruire();  // libère l'instance (pour valgrind)

    Hasard(const Hasard&) = delete;
    Hasard& operator=(const Hasard&) = delete;

    void initialiser(unsigned graine);
    int entier(int a, int b);  // uniforme dans [a, b]
    bool proba(double p);      // true avec la probabilité p
    std::mt19937& generateur();  // pour std::shuffle

private:
    Hasard();
    static Hasard* instance;
    std::mt19937 m_gen;
};

} // namespace eco
