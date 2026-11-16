/**
 * @brief Classe représentant un organisme dans l'écosystème. Ca peut etre un animal ou de l'herbe ou meme autre chose pour l'extension du projet.
 * 
 * Il permet de créer un organisme avec une position initiale.
 * Il contient également des méthodes pour :
 *     - obtenir sa position, son âge et son état de vie
 *     - marquer l'organisme comme mort (car son etat )
 *     - vieillir l'organisme (car l'âge est privé)
 *     - changer sa position (car pos est privée)
 *     - afficher les informations de l'organisme dans un flux de sortie
 */

#include "eco/Organisme.hpp"

namespace eco {

Organisme::Organisme(Position pos) : m_pos(pos) {} 

Position Organisme::position() const { 
    return m_pos; }
int Organisme::age() const { 
    return m_age; }
bool Organisme::estVivant() const { 
    return m_vivant; }
void Organisme::mourir() {
    m_vivant = false;
}
void Organisme::vieillir() {
    m_age++;
}
void Organisme::setPosition(Position p) {
    m_pos = p;
}

std::ostream& operator<<(std::ostream& os, const Organisme& o) {
    os << "Position: " << o.position() << ", Age: " << o.age() << ", Vivant: " << o.estVivant();
    return os;
}

} // namespace eco
