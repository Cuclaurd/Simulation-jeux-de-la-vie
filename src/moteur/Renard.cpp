#include "eco/Renard.hpp"

/**
 * @brief    Classe représentant un renard dans l'écosystème dans eco.
 * 
 * Il permet de créer un renard avec une position et une énergie initiale et de gérer sa destruction en decrementant le nombre de renards vivants.
 * Il contient également des méthodes pour :
 *     - savoir si le renard peut manger un autre organisme (dans notre cas il peut manger des lapins)
 *     - créer un petit renard en initialisant sa position et son énergie
 *     - obtenir l'effectif de renards vivants total.
 */ 
namespace eco {

int Renard ::nb = 0; // nombre de renards vivants quand le programme est lancé

Renard::Renard(Position pos, int energie) : Animal(pos, energie) {
    nb++;
}
Renard::~Renard() {
    nb--;
}

Espece Renard::espece() const { return Espece::RENARD; }

bool Renard::peutManger(const Organisme& cible) const { 
    return cible.espece() == Espece::LAPIN;
 }

Animal* Renard::creerPetit(Position pos) const {
    return new Renard(pos, energie());  
 }

int Renard::effectif() { return nb; }

} // namespace eco          
