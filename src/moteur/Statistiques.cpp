#include "eco/Statistiques.hpp"

#include "eco/Monde.hpp"

namespace eco {

// TODO (B) : tout le fichier

void Statistiques::enregistrer(const Monde& /*monde*/) {
    // ajouter monde.effectif(e) à m_historique[e] pour chaque espèce
}

const std::vector<int>& Statistiques::historique(Espece /*e*/) const {
    // PROVISOIRE : il faut bien renvoyer une référence vers quelque chose
    static const std::vector<int> vide;
    return vide;
}

int Statistiques::dernier(Espece /*e*/) const { return 0; }

int Statistiques::nbTours() const { return 0; }

void Statistiques::exporterCSV(const std::string& /*fichier*/) const {
    // en-tête "tour,herbe,lapin,renard" puis une ligne par tour
}

} // namespace eco
