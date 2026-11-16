

#pragma once

#include <ostream>

#include "eco/Espece.hpp"
#include "eco/Position.hpp"

/**
 * @brief Classe représentant un organisme dans l'écosystème. 
 * Le constructeur prend en paramètre la position initiale de l'organisme.
 * 
 * Il contient également des méthodes pour acceder au position, l'âge et 
 * l'état de vie de l'organisme, ainsi que pour le marquer comme mort, vieillir, 
 * changer sa position et afficher ses informations dans un flux de sortie.
 */

namespace eco {

class Monde;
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

    friend std::ostream& operator<<(std::ostream& os, const Organisme& o); // friend permet d'accéder aux membres privés de la classe 
                                                                            //Organisme pour afficher ses informations dans un flux de sortie.

protected:
    void vieillir();
    void setPosition(Position p);

private:
    Position m_pos;
    int m_age = 0;
    bool m_vivant = true;
};

} // namespace eco
