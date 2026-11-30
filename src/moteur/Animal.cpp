/**
 * @brief Implémente le comportement commun aux animaux.
 *
 * Un animal vieillit, dépense de l'énergie, cherche de la nourriture, se
 * déplace et peut se reproduire selon la configuration du monde.
 */
#include "eco/Animal.hpp"

#include <vector>

#include "eco/Hasard.hpp"
#include "eco/Monde.hpp"

namespace eco {

Animal::Animal(Position pos, int energie) : Organisme(pos), m_energie(energie) {}

void Animal::agir(Monde& monde) {
    vieillir();
    perdreEnergie(1);

    int ageMax;
    int gain;
    int seuilReproduction;
    double probabiliteReproduction;

    //Instantiation des variables en fonction de l'espèce de l'animal

    if (espece() == Espece::LAPIN) {
        ageMax = monde.config().get<int>("lapin.ageMax");
        gain = monde.config().get<int>("lapin.gain");
        seuilReproduction = monde.config().get<int>("lapin.seuilRepro");
        probabiliteReproduction = monde.config().get<double>("lapin.probaRepro");
    } else {
        ageMax = monde.config().get<int>("renard.ageMax");
        gain = monde.config().get<int>("renard.gain");
        seuilReproduction = monde.config().get<int>("renard.seuilRepro");
        probabiliteReproduction = monde.config().get<double>("renard.probaRepro");
    }

    // Récupération des positions des voisins de l'animal
    const auto voisins = monde.animaux().voisins(position());

    // Vérification de la condition de mort de l'animal
    if (m_energie <= 0 || age() > ageMax) {
        mourir();
        return;
    }

    // Vérification de la présence de nourriture dans les cases voisines
    std::vector<Position> nourriture;
    bool aMange = false;
    for (std::size_t i = 0; i < voisins.size(); ++i) {
        const Position& voisin = voisins[i];
        Organisme* cible = monde.animaux()(voisin);
        if (cible == nullptr) {
            cible = monde.sol()(voisin);
        }
        if (cible != nullptr && cible->estVivant() && peutManger(*cible)) {
            nourriture.push_back(voisin);
        }
    }

    // Détermination de la destination de l'animal : soit il mange, soit il se déplace vers une case libre
    Position destination = position();
    if (!nourriture.empty()) {
        destination = nourriture[static_cast<std::size_t>(
            Hasard::get().entier(0, static_cast<int>(nourriture.size()) - 1))];
        Animal* proie = monde.animaux()(destination);
        if (proie != nullptr) {
            proie->mourir();
            monde.animaux()(destination) = nullptr;
        } else {
            delete monde.sol()(destination);
            monde.sol()(destination) = nullptr;
        }
        aMange = true;
        gagnerEnergie(gain);
    } else {
        std::vector<Position> libres;
        for (std::size_t i = 0; i < voisins.size(); ++i) {
            const Position& voisin = voisins[i];
            if (monde.animaux()(voisin) == nullptr) {
                libres.push_back(voisin);
            }
        }
        if (!libres.empty()) {
            destination = libres[static_cast<std::size_t>(
                Hasard::get().entier(0, static_cast<int>(libres.size()) - 1))];
        }
    }
    // Déplacement de l'animal vers la destination choisie

    monde.animaux()(position()) = nullptr;
    setPosition(destination);
    monde.animaux()(position()) = this;

    // Vérification de la possibilité de reproduction après le déplacement et l'alimentation
    if (aMange &&
        m_energie >= seuilReproduction &&
        Hasard::get().proba(probabiliteReproduction)) {
        std::vector<Position> libres;
        const std::vector<Position> voisinsActuels =
            monde.animaux().voisins(position());
        for (std::size_t i = 0; i < voisinsActuels.size(); ++i) {
            const Position& voisin = voisinsActuels[i];
            if (monde.animaux()(voisin) == nullptr) {
                libres.push_back(voisin);
            }
        }
        if (!libres.empty()) {
            const Position place = libres[static_cast<std::size_t>(
                Hasard::get().entier(0, static_cast<int>(libres.size()) - 1))];
            Animal* petit = creerPetit(place);
            monde.animaux()(place) = petit;
            monde.ajouterNaissance(petit);
        }
    }
}

int Animal::energie() const { return m_energie; }

void Animal::gagnerEnergie(int quantite) { m_energie += quantite; }

void Animal::perdreEnergie(int quantite) {
    m_energie -= quantite;
}

} // namespace eco
