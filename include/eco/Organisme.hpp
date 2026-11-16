#pragma once

#include <ostream>

#include "eco/Espece.hpp"
#include "eco/Position.hpp"

namespace eco {

class Monde;

// Tout ce qui vit sur la grille. Classe abstraite.
// Responsable : A
class Organisme {
public:
    explicit Organisme(Position pos);
    virtual ~Organisme() = default;

    virtual void agir(Monde& monde) = 0;
    virtual Espece espece() const = 0;

    Position position() const;
    int age() const;
    bool estVivant() const;
    void mourir();  // marque seulement l'organisme mort (supprimé en fin de tour)

    friend std::ostream& operator<<(std::ostream& os, const Organisme& o);

protected:
    void vieillir();
    void setPosition(Position p);

private:
    Position m_pos;
    int m_age = 0;
    bool m_vivant = true;
};

} // namespace eco
