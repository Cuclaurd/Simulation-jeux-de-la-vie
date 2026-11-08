#pragma once

#include "eco/Organisme.hpp"

namespace eco {

// Nourriture des lapins, ne bouge pas.
// Responsable : A
class Herbe : public Organisme {
public:
    explicit Herbe(Position pos);

    void agir(Monde& monde) override;  // ne fait rien
    Espece espece() const override;
};

} // namespace eco
