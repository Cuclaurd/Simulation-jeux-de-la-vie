/**
 * @brief Implémente le chargement et l'accès à la configuration.
 *
 * Le fichier est lu sous forme de paires clé-valeur, puis les valeurs sont
 * vérifiées avant d'être stockées.
 */
#include "eco/Config.hpp"

#include <fstream>
#include <sstream>

namespace eco {

namespace {

// Enlève les espaces et tabulations au début et à la fin d'une chaîne
std::string nettoyer(const std::string& s) {
    const std::string blancs = " \t\r";
    const auto debut = s.find_first_not_of(blancs);
    if (debut == std::string::npos) return "";  // que des blancs
    const auto fin = s.find_last_not_of(blancs);
    return s.substr(debut, fin - debut + 1);
}

// Une probabilité doit être dans [0, 1]
bool estProbabilite(const std::string& cle) {
    return cle.find("proba") != std::string::npos ||
           cle.find("pousse") != std::string::npos;
}

} // namespace

void Config::charger(const std::string& fichier) {
    // 1. Ouvrir le fichier
    std::ifstream in(fichier);
    if (!in) {
        throw ConfigException("impossible d'ouvrir le fichier '" + fichier + "'");
    }

    std::string ligne;
    int numero = 0;

    // 2. Lire chaque ligne
    while (std::getline(in, ligne)) {
        ++numero;
        const std::string ou = fichier + ", ligne " + std::to_string(numero) + " : ";

        // 3. Supprimer le commentaire (tout ce qui suit '#')
        const auto diese = ligne.find('#');
        if (diese != std::string::npos) ligne = ligne.substr(0, diese);

        // 4. Ignorer les lignes vides
        ligne = nettoyer(ligne);
        if (ligne.empty()) continue;

        // 5. Séparer clé et valeur autour du '='
        const auto egal = ligne.find('=');
        if (egal == std::string::npos) {
            throw ConfigException(ou + "'=' manquant");
        }
        const std::string cle = nettoyer(ligne.substr(0, egal));
        const std::string texte = nettoyer(ligne.substr(egal + 1));
        if (cle.empty()) throw ConfigException(ou + "clé manquante");
        if (texte.empty()) throw ConfigException(ou + "valeur manquante pour '" + cle + "'");

        // 6. Convertir la valeur en nombre (tout le texte doit être un nombre)
        std::istringstream flux(texte);
        double valeur;
        std::string reste;
        if (!(flux >> valeur) || (flux >> reste)) {
            throw ConfigException(ou + "valeur non numérique '" + texte + "' pour '" + cle + "'");
        }

        // 7. Vérifier les bornes
        if (valeur < 0) {
            throw ConfigException(ou + "'" + cle + "' ne peut pas être négatif");
        }
        if (estProbabilite(cle) && valeur > 1) {
            throw ConfigException(ou + "'" + cle + "' est une probabilité, elle doit être entre 0 et 1");
        }
        if ((cle == "grille.largeur" || cle == "grille.hauteur") && valeur < 1) {
            throw ConfigException(ou + "'" + cle + "' doit valoir au moins 1");
        }

        // 8. Stocker la valeur
        m_valeurs[cle] = valeur;
    }
}

bool Config::contient(const std::string& cle) const {
    return m_valeurs.count(cle) > 0;
}

void Config::set(const std::string& cle, double valeur) {
    m_valeurs[cle] = valeur;
}

} // namespace eco
