#pragma once

#include "eco/Animal.hpp"

namespace eco {

// Responsable : A
class Renard : public Animal {
public:
    Renard(Position pos, int energie);
    ~Renard() override;  // décrémente nb

    Espece espece() const override;
    bool peutManger(const Organisme& cible) const override;
    Animal* creerPetit(Position pos) const override;

    static int effectif();

private:
    static int nb;  // nombre de renards vivants (incrémenté par le constructeur)
};

} // namespace eco
