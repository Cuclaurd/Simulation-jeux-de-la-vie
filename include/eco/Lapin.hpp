#pragma once

#include "eco/Animal.hpp"

namespace eco {

// Responsable : A
class Lapin : public Animal {
public:
    Lapin(Position pos, int energie);
    ~Lapin() override;  // décrémente nb

    Espece espece() const override;
    bool peutManger(const Organisme& cible) const override;
    Animal* creerPetit(Position pos) const override;

    static int effectif();

private:
    static int nb;  // nombre de lapins vivants (incrémenté par le constructeur)
};

} // namespace eco
