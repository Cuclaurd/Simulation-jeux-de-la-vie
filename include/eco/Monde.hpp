#pragma once

#include <vector>

#include "eco/Animal.hpp"
#include "eco/Config.hpp"
#include "eco/Espece.hpp"
#include "eco/Grid.hpp"
#include "eco/Herbe.hpp"

namespace eco {

// Possède et fait vivre tous les organismes.
// Responsable : A
class Monde {
public:
    explicit Monde(const Config& config);
    ~Monde();  // libère tous les organismes

    Monde(const Monde&) = delete;             // règle des trois :
    Monde& operator=(const Monde&) = delete;  // copie interdite

    void peupler();  // herbe + lapins + renards initiaux
    void tour();     // un tour complet de simulation

    int numeroTour() const;
    int effectif(Espece e) const;

    // Lecture seule : utilisée par les afficheurs et les statistiques.
    const Grid<Herbe*>& sol() const;
    const Grid<Animal*>& animaux() const;
    const Config& config() const;

    // Accès en écriture : utilisé par Animal::agir().
    Grid<Herbe*>& sol();
    Grid<Animal*>& animaux();
    void ajouterNaissance(Animal* petit);  // le petit n'agira qu'au tour suivant

private:
    Config m_config;
    Grid<Herbe*> m_sol;
    Grid<Animal*> m_animaux;
    std::vector<Animal*> m_liste;
    std::vector<Animal*> m_naissances;
    int m_tour = 0;
};

} // namespace eco
