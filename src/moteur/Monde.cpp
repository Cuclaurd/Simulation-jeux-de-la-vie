#include "eco/Monde.hpp"

namespace eco {

Monde::Monde(const Config& config)
    : m_config(config),
      m_sol(config.get<int>("grille.largeur"), config.get<int>("grille.hauteur"), nullptr),
      m_animaux(config.get<int>("grille.largeur"), config.get<int>("grille.hauteur"), nullptr) {}

Monde::~Monde() {
    for (auto& ligne : m_sol) {
        for (auto& herbe : ligne) {
            delete herbe;
        }
    }
}

void Monde::peupler() {
    // TODO (A)
}

void Monde::tour() {
    // TODO (A) :
    // 1. l'herbe repousse
    // 2. std::shuffle de m_liste avec Hasard::get().generateur()
    // 3. chaque animal vivant agit (tester estVivant() avant agir())
    // 4. les morts sont seulement marqués
    // 5. delete des morts, ajout des nouveau-nés
    ++m_tour;
}

int Monde::numeroTour() const { return m_tour; }

int Monde::effectif(Espece e) const {
    int effectif = 0;
    effectif += (Lapin::effectif();
    effectif += (Renard::effectif();
    return effectif;
}

const Grid<Herbe*>& Monde::sol() const { return m_sol; }
const Grid<Animal*>& Monde::animaux() const { return m_animaux; }
const Config& Monde::config() const { return m_config; }
Grid<Herbe*>& Monde::sol() { return m_sol; }
Grid<Animal*>& Monde::animaux() { return m_animaux; }

void Monde::ajouterNaissance(Animal* petit) { m_naissances.push_back(petit); }

} // namespace eco
