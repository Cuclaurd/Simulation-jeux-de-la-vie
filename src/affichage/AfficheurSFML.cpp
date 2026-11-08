#include "eco/AfficheurSFML.hpp"

#include "eco/Monde.hpp"
#include "eco/Statistiques.hpp"

namespace eco {

AfficheurSFML::AfficheurSFML(int largeurGrille, int hauteurGrille, int tailleCase)
    : m_fenetre(sf::VideoMode(static_cast<unsigned>(largeurGrille * tailleCase * 2),
                              static_cast<unsigned>(hauteurGrille * tailleCase)),
                "EcoSim"),
      m_tailleCase(tailleCase) {}

void AfficheurSFML::afficher(const Monde& /*monde*/, const Statistiques& /*stats*/) {
    // TODO (B) : événements, grille à gauche, courbes à droite
    m_fenetre.clear();
    m_fenetre.display();
}

bool AfficheurSFML::estOuvert() const { return m_fenetre.isOpen(); }

} // namespace eco
