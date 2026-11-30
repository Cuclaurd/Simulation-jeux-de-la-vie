/**
 * @brief Point d'entrée de la simulation en mode terminal.
 *
 * Charge la configuration, initialise le monde, exécute les tours et exporte
 * les statistiques.
 */
#include <iostream>

#include "eco/AfficheurTerminal.hpp"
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
    eco::AfficheurTerminal afficheur;

    const int tours = config.get<int>("tours");
    for (int t = 0; t < tours; ++t) {
        monde.tour();
        stats.enregistrer(monde);
        afficheur.afficher(monde, stats);
    }

    stats.exporterCSV("populations.csv");
    eco::Hasard::detruire();
    return 0;
}
