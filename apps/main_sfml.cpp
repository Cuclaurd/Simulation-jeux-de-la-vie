#include <iostream>

#include "eco/AfficheurSFML.hpp"
#include "eco/Config.hpp"
#include "eco/Hasard.hpp"
#include "eco/Monde.hpp"
#include "eco/Statistiques.hpp"

int main(int argc, char* argv[]) {
    const std::string fichier = argc > 1 ? argv[1] : "ecosim.conf";

    eco::Config config;
    try {
        config.charger(fichier);
    } catch (const eco::ConfigException& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    eco::Hasard::get().initialiser(config.get<unsigned>("graine"));

    eco::Monde monde(config);
    monde.peupler();

    eco::Statistiques stats;
    // Clés facultatives : pause entre deux tours (ms) et taille d'une case (pixels)
    const int pauseMs = config.contient("affichage.pause") ? config.get<int>("affichage.pause") : 80;
    const int tailleCase = config.contient("affichage.case") ? config.get<int>("affichage.case") : 10;
    eco::AfficheurSFML afficheur(config.get<int>("grille.largeur"),
                                 config.get<int>("grille.hauteur"), tailleCase, pauseMs);

    // Fermer la fenêtre arrête la simulation en cours de route.
    const int tours = config.get<int>("tours");
    for (int t = 0; t < tours && afficheur.estOuvert(); ++t) {
        monde.tour();
        stats.enregistrer(monde);
        afficheur.afficher(monde, stats);
    }

    stats.exporterCSV("populations.csv");

    // Simulation finie : on laisse le dernier état affiché jusqu'à la fermeture.
    while (afficheur.estOuvert()) {
        afficheur.afficher(monde, stats);
    }

    eco::Hasard::detruire();
    return 0;
}
