#pragma once

#include <SFML/Graphics.hpp>

#include "eco/Afficheur.hpp"

namespace eco {

// Fenêtre : grille à gauche, courbes des populations (300 derniers tours) à droite.
// Responsable : B
class AfficheurSFML : public Afficheur {
public:
    AfficheurSFML(int largeurGrille, int hauteurGrille, int tailleCase = 10);
    void afficher(const Monde& monde, const Statistiques& stats) override;

    bool estOuvert() const;

private:
    sf::RenderWindow m_fenetre;
    int m_tailleCase;
};

} // namespace eco
