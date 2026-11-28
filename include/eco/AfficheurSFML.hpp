#pragma once

#include <SFML/Graphics.hpp>

#include "eco/Afficheur.hpp"
#include "eco/Espece.hpp"

namespace eco {

// Fenêtre : grille à gauche, courbes des populations (300 derniers tours) à droite.
// Espace : pause / reprise. Fermer la fenêtre arrête la simulation.
// Responsable : B
class AfficheurSFML : public Afficheur {
public:
    AfficheurSFML(int largeurGrille, int hauteurGrille, int tailleCase = 10, int pauseMs = 80);
    void afficher(const Monde& monde, const Statistiques& stats) override;

    bool estOuvert() const;

private:
    void traiterEvenements();
    void dessiner(const Monde& monde, const Statistiques& stats);
    void dessinerGrille(const Monde& monde);
    void dessinerCourbes(const Monde& monde, const Statistiques& stats);
    void ecrire(const std::string& texte, float x, float y, sf::Color couleur,
                unsigned taille = 14);

    sf::RenderWindow m_fenetre;
    int m_tailleCase;
    int m_pauseMs;
    float m_largeurGrillePx;  // la grille occupe [0, m_largeurGrillePx[
    float m_hauteurPx;
    sf::Font m_police;
    bool m_policeOk = false;  // pas de police trouvée -> pas de texte, mais pas de plantage
    bool m_pause = false;
};

} // namespace eco
