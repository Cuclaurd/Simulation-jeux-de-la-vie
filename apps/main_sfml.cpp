/**
 * @brief Point d'entrée de la version graphique.
 *
 * Cette version instancie actuellement une fenêtre SFML; la boucle de
 * simulation et son affichage restent à compléter.
 */
#include "eco/AfficheurSFML.hpp"

// TODO (B) étape 1 : vérifier qu'une fenêtre SFML vide s'ouvre.
// TODO (B) étape 6 : même boucle que main_terminal.cpp avec AfficheurSFML.
int main() {
    eco::AfficheurSFML afficheur(80, 40);
    return 0;
}
