/**
 * @brief Enregistre et exporte l'évolution des populations.
 *
 * Les effectifs de chaque espèce sont conservés tour par tour et peuvent être
 * écrits dans un fichier CSV.
 */
#include "eco/Statistiques.hpp"

#include <fstream>
#include <stdexcept>

#include "eco/Monde.hpp"

namespace eco {

namespace {

// Les trois espèces, dans l'ordre des colonnes du CSV
const Espece ESPECES[] = {Espece::HERBE, Espece::LAPIN, Espece::RENARD};

} // namespace

// Ajoute l'effectif actuel de chaque espèce au bout de son historique
void Statistiques::enregistrer(const Monde& monde) {
    for (Espece e : ESPECES) {
        m_historique[e].push_back(monde.effectif(e));
    }
}

// Renvoie tout l'historique d'une espèce (vide si rien n'a été enregistré)
const std::vector<int>& Statistiques::historique(Espece e) const {
    // static : ce vector existe jusqu'à la fin du programme,
    // on peut donc renvoyer une référence vers lui sans danger
    static const std::vector<int> vide;

    auto it = m_historique.find(e);  // find() et pas [] : la fonction est const
    if (it == m_historique.end()) return vide;
    return it->second;
}

// Renvoie l'effectif au dernier tour enregistré (0 si aucun)
int Statistiques::dernier(Espece e) const {
    const std::vector<int>& h = historique(e);
    if (h.empty()) return 0;  // back() sur un vector vide = comportement indéfini
    return h.back();
}

// Nombre de tours enregistrés (toutes les espèces ont la même longueur)
int Statistiques::nbTours() const {
    return static_cast<int>(historique(Espece::HERBE).size());
}

// Écrit "tour,herbe,lapin,renard" puis une ligne par tour
void Statistiques::exporterCSV(const std::string& fichier) const {
    std::ofstream out(fichier);
    if (!out) {
        throw std::runtime_error("impossible d'écrire le fichier '" + fichier + "'");
    }

    // En-tête
    out << "tour";
    for (Espece e : ESPECES) out << ',' << nomEspece(e);
    out << '\n';

    // Une ligne par tour (numérotés à partir de 1)
    for (int t = 0; t < nbTours(); ++t) {
        out << t + 1;
        for (Espece e : ESPECES) out << ',' << historique(e)[t];
        out << '\n';
    }
}

} // namespace eco
