#pragma once

namespace eco {

class Monde;
class Statistiques;

// Affichage interchangeable : le moteur ne connaît que cette interface.
// Responsable : B
class Afficheur {
public:
    virtual ~Afficheur() = default;
    virtual void afficher(const Monde& monde, const Statistiques& stats) = 0;
};

} // namespace eco
