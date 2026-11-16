#pragma once

#include <map>
#include <string>
#include <vector>

#include "eco/Espece.hpp"

namespace eco {

class Monde;

// Historique des effectifs, tour par tour.
// Responsable : B
class Statistiques {
public:
    void enregistrer(const Monde& monde);  // utilise Monde::effectif()

    const std::vector<int>& historique(Espece e) const;
    int dernier(Espece e) const;
    int nbTours() const;

    void exporterCSV(const std::string& fichier) const;

private:
    std::map<Espece, std::vector<int>> m_historique;
};

} // namespace eco
