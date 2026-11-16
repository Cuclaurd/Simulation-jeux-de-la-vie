/**
 * @brief Classe représentant un lapin dans l'écosystème dans eco.
 * 
 * Il permet de créer un lapin avec une position et une énergie initiale et de gérer sa destruction en decrementant le nombre de lapins vivants. 
 * Il contient egalement des methodes pour :
 *     - savoir si le lapin peut manger un autre organisme (dans notre cas il peut manger de l'herbe)
 *     - créer un petit lapin en initialisant sa position et son énergie
 *     - obtenir l'effectif de lapins vivants total.
 */

#include "eco/Lapin.hpp"

namespace eco {

int Lapin::nb = 0;

Lapin::Lapin(Position pos, int energie) : Animal(pos, energie) {
    nb++;
}

Lapin::~Lapin() {
    nb--;
}

Espece Lapin::espece() const { return Espece::LAPIN; }

bool Lapin::peutManger(const Organisme& cible) const {
    return cible.espece() == Espece::HERBE;
}

Animal* Lapin::creerPetit(Position pos) const {
    return new Lapin(pos, energie());
}

int Lapin::effectif() { return nb; }

} // namespace eco
