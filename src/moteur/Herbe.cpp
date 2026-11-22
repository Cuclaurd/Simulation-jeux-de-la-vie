/**
 * @brief Classe représentant de l'herbe dans l'écosystème.
 * Elle hérite de la classe Organisme et redéfinit les méthodes agir() et espece() pour spécifier le comportement de l'herbe dans le monde.
 * L'herbe ne bouge pas et ne fait rien lorsqu'elle agit, mais elle vieillit avec le temps (pour l'instant).
 * Elle est utilisée comme nourriture pour les lapins.
 */

#include "eco/Herbe.hpp"

namespace eco {

Herbe::Herbe(Position pos) : Organisme(pos) {}

void Herbe::agir(Monde& /*monde*/) {
    vieillir();
}

Espece Herbe::espece() const { return Espece::HERBE; }

} 
