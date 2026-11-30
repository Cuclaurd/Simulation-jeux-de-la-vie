/**
 * @brief Gère les organismes et les tours de simulation.
 *
 * Le monde peuple les grilles, fait agir les organismes, puis nettoie les
 * morts et ajoute les naissances en fin de tour.
 */
#include <algorithm>

#include "eco/Hasard.hpp"
#include "eco/Herbe.hpp"
#include "eco/Lapin.hpp"
#include "eco/Renard.hpp"
#include "eco/Monde.hpp"

namespace eco {

Monde::Monde(const Config& config)
    : m_config(config),
      m_sol(config.get<int>("grille.largeur"), config.get<int>("grille.hauteur"), nullptr),
      m_animaux(config.get<int>("grille.largeur"), config.get<int>("grille.hauteur"), nullptr) {}

Monde::~Monde() {
    for (int y = 0; y < m_sol.hauteur(); ++y) {
        for (int x = 0; x < m_sol.largeur(); ++x) {
            delete m_sol(x, y);
            m_sol(x, y) = nullptr;
        }
    }

    for (int y = 0; y < m_animaux.hauteur(); ++y) {
        for (int x = 0; x < m_animaux.largeur(); ++x) {
            delete m_animaux(x, y);
            m_animaux(x, y) = nullptr;
        }
    }
}

void Monde::peupler() {
    const int largeur = m_config.get<int>("grille.largeur");
    const int hauteur = m_config.get<int>("grille.hauteur");

    // Initialisation du sol : une touffe d'herbe sur chaque case.
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            m_sol(x, y) = new Herbe(Position{x, y});
        }
    }

    const int nbLapins = m_config.get<int>("lapin.initial");
    for (int i = 0; i < nbLapins; ++i) {
        Position position;

        do {
            position = {
                Hasard::get().entier(0, largeur - 1),
                Hasard::get().entier(0, hauteur - 1)
            };
        } while (m_animaux(position) != nullptr);

        Animal* lapin = new Lapin(
            position,
            m_config.get<int>("lapin.energie")
        );

        m_animaux(position) = lapin;
        m_liste.push_back(lapin);
    }

    const int nbRenards = m_config.get<int>("renard.initial");
    for (int i = 0; i < nbRenards; ++i) {
        Position position;

        do {
            position = {
                Hasard::get().entier(0, largeur - 1),
                Hasard::get().entier(0, hauteur - 1)
            };
        } while (m_animaux(position) != nullptr);

        Animal* renard = new Renard(
            position,
            m_config.get<int>("renard.energie")
        );

        m_animaux(position) = renard;
        m_liste.push_back(renard);
    }
}

void Monde::tour() {
    const int largeur = m_config.get<int>("grille.largeur");
    const int hauteur = m_config.get<int>("grille.hauteur");
    const double probabilitePousse =
        m_config.get<double>("herbe.pousse");

    // 1. Repousse de l'herbe.
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            if (m_sol(x, y) == nullptr &&
                Hasard::get().proba(probabilitePousse)) {
                m_sol(x, y) = new Herbe(Position{x, y});
            }
        }
    }

    // 2. Mélange de l'ordre d'action.
    std::shuffle(m_liste.begin(), m_liste.end(),
                 Hasard::get().generateur());

    // 3. Action des animaux encore vivants.
    for (Animal* animal : m_liste) {
        if (animal != nullptr && animal->estVivant()) {
            animal->agir(*this);
        }
    }

    // 4. Suppression des animaux morts.
    for (auto it = m_liste.begin(); it != m_liste.end();) {
        Animal* animal = *it;

        if (animal != nullptr && !animal->estVivant()) {
            if (m_animaux(animal->position()) == animal) {
                m_animaux(animal->position()) = nullptr;
            }
            delete animal;
            it = m_liste.erase(it);
        } else {
            ++it;
        }
    }

    // 5. Les naissances n'agissent qu'au prochain tour.
    for (Animal* petit : m_naissances) {
        m_liste.push_back(petit);
    }
    m_naissances.clear();

    ++m_tour;
}

int Monde::numeroTour() const { return m_tour; }

int Monde::effectif(Espece e) const {
    int effectif = 0;
    if (e == Espece::LAPIN) {
        effectif = Lapin::effectif();
    } else if (e == Espece::RENARD) {
        effectif = Renard::effectif();
    } else if (e == Espece::HERBE) {
        for (int y = 0; y < m_sol.hauteur(); ++y) {
            for (int x = 0; x < m_sol.largeur(); ++x) {
                if (m_sol(x, y) != nullptr) {
                    ++effectif;
                }
            }
        }
    }
        
    return effectif;
}

const Grid<Herbe*>& Monde::sol() const { return m_sol; }
const Grid<Animal*>& Monde::animaux() const { return m_animaux; }
const Config& Monde::config() const { return m_config; }
Grid<Herbe*>& Monde::sol() { return m_sol; }
Grid<Animal*>& Monde::animaux() { return m_animaux; }

void Monde::ajouterNaissance(Animal* petit) { m_naissances.push_back(petit); }

} // namespace eco
