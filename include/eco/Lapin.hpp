#pragma once

#include "eco/Animal.hpp"

/**
 * @brief Classe représentant un lapin dans l'écosystème. 
 * On utilise override pour redéfinir les méthodes de la classe Animal et const pour indiquer que certaines méthodes ne modifient pas l'état de l'objet (position, énergie, etc.).
 */

namespace eco {

class Lapin : public Animal {
public:
    Lapin(Position pos, int energie);
    ~Lapin() override; 

    Espece espece() const override;
    bool peutManger(const Organisme& cible) const override;
    Animal* creerPetit(Position pos) const override;

    static int effectif();

private:
    static int nb;  // nombre de lapins vivants (incrémenté par le constructeur)
};

} // namespace eco
