/**
 * @brief Classe représentant un renard dans l'écosystème dans eco.
 * On utilise override pour redéfinir les méthodes de la classe Animal et const pour indiquer que certaines méthodes ne modifient pas l'état de l'objet (position, énergie, etc.).
 */ 

#pragma once

#include "eco/Animal.hpp"
namespace eco {
class Renard : public Animal {
public:
    Renard(Position pos, int energie);
    ~Renard() override; 

    Espece espece() const override;
    bool peutManger(const Organisme& cible) const override;
    Animal* creerPetit(Position pos) const override; 

    static int effectif();

private:
    static int nb;  // nombre de renards vivants (incrémenté par le constructeur)
};

} // namespace eco
