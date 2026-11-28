#include "eco/AfficheurSFML.hpp"

#include <algorithm>
#include <string>
#include <vector>

#include "eco/Monde.hpp"
#include "eco/Statistiques.hpp"

namespace eco {

namespace {

const std::size_t NB_TOURS_COURBES = 300;  // largeur de la fenêtre glissante des courbes
const float MARGE = 10.f;
const float HAUT_TEXTE = 70.f;  // place réservée au texte au-dessus des courbes

const sf::Color FOND(20, 20, 24);
const sf::Color SOL(45, 35, 25);  // case sans herbe ni animal
const sf::Color CADRE(90, 90, 100);
const sf::Color TEXTE(220, 220, 220);

// Même légende que l'afficheur terminal : herbe verte, lapins blancs, renards rouges.
sf::Color couleur(Espece e) {
    switch (e) {
        case Espece::HERBE:  return sf::Color(50, 160, 60);
        case Espece::LAPIN:  return sf::Color(240, 240, 240);
        case Espece::RENARD: return sf::Color(230, 60, 50);
    }
    return sf::Color::Magenta;
}

// Quelques emplacements usuels ; le premier qui se charge est utilisé.
const char* const POLICES[] = {
    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    "/usr/share/fonts/TTF/DejaVuSans.ttf",
    "/usr/share/fonts/dejavu/DejaVuSans.ttf",
    "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
};

} // namespace

AfficheurSFML::AfficheurSFML(int largeurGrille, int hauteurGrille, int tailleCase, int pauseMs)
    : m_fenetre(sf::VideoMode(static_cast<unsigned>(largeurGrille * tailleCase * 2),
                              static_cast<unsigned>(hauteurGrille * tailleCase)),
                "EcoSim", sf::Style::Titlebar | sf::Style::Close),
      m_tailleCase(tailleCase),
      m_pauseMs(pauseMs),
      m_largeurGrillePx(static_cast<float>(largeurGrille * tailleCase)),
      m_hauteurPx(static_cast<float>(hauteurGrille * tailleCase)) {
    m_fenetre.setFramerateLimit(60);
    for (const char* chemin : POLICES) {
        if (m_police.loadFromFile(chemin)) {
            m_policeOk = true;
            break;
        }
    }
}

bool AfficheurSFML::estOuvert() const { return m_fenetre.isOpen(); }

void AfficheurSFML::afficher(const Monde& monde, const Statistiques& stats) {
    traiterEvenements();
    if (!m_fenetre.isOpen()) {
        return;
    }
    dessiner(monde, stats);

    // En pause : on bloque ici en continuant à rafraîchir la fenêtre
    // (sinon elle ne répondrait plus) jusqu'à la reprise ou la fermeture.
    while (m_pause && m_fenetre.isOpen()) {
        traiterEvenements();
        dessiner(monde, stats);  // display() est limité à 60 i/s : pas de boucle à 100 % CPU
    }

    if (m_pauseMs > 0 && m_fenetre.isOpen()) {
        sf::sleep(sf::milliseconds(m_pauseMs));
    }
}

void AfficheurSFML::traiterEvenements() {
    sf::Event ev;
    while (m_fenetre.pollEvent(ev)) {
        if (ev.type == sf::Event::Closed) {
            m_fenetre.close();
        } else if (ev.type == sf::Event::KeyPressed) {
            if (ev.key.code == sf::Keyboard::Space) {
                m_pause = !m_pause;
            } else if (ev.key.code == sf::Keyboard::Escape) {
                m_fenetre.close();
            }
        }
    }
}

void AfficheurSFML::dessiner(const Monde& monde, const Statistiques& stats) {
    m_fenetre.clear(FOND);
    dessinerGrille(monde);
    dessinerCourbes(monde, stats);
    m_fenetre.display();
}

void AfficheurSFML::dessinerGrille(const Monde& monde) {
    const Grid<Herbe*>& sol = monde.sol();
    const Grid<Animal*>& animaux = monde.animaux();

    // Toutes les cases dans un seul tableau de sommets : un seul appel à draw().
    sf::VertexArray cases(sf::Quads);
    const float t = static_cast<float>(m_tailleCase);
    const float bord = m_tailleCase > 3 ? 1.f : 0.f;  // fin liseré entre les cases

    for (int y = 0; y < sol.hauteur(); ++y) {
        for (int x = 0; x < sol.largeur(); ++x) {
            // Un animal masque l'herbe de sa case.
            sf::Color c = SOL;
            const Animal* animal = animaux(x, y);
            if (animal != nullptr && animal->estVivant()) {
                c = couleur(animal->espece());
            } else if (sol(x, y) != nullptr) {
                c = couleur(Espece::HERBE);
            }

            const float px = x * t;
            const float py = y * t;
            cases.append(sf::Vertex(sf::Vector2f(px, py), c));
            cases.append(sf::Vertex(sf::Vector2f(px + t - bord, py), c));
            cases.append(sf::Vertex(sf::Vector2f(px + t - bord, py + t - bord), c));
            cases.append(sf::Vertex(sf::Vector2f(px, py + t - bord), c));
        }
    }
    m_fenetre.draw(cases);
}

void AfficheurSFML::dessinerCourbes(const Monde& monde, const Statistiques& stats) {
    const float x0 = m_largeurGrillePx + MARGE;
    const float largeur = m_largeurGrillePx - 2 * MARGE;

    // En-tête : tour courant, état, effectifs.
    std::string titre = "EcoSim - tour " + std::to_string(monde.numeroTour());
    if (m_pause) {
        titre += "   [PAUSE]";
    }
    ecrire(titre, x0, MARGE - 4.f, TEXTE, 16);
    ecrire("Espace : pause   Echap : quitter", x0 + largeur - 230.f, MARGE - 2.f,
           sf::Color(140, 140, 140), 12);

    const Espece especes[] = {Espece::HERBE, Espece::LAPIN, Espece::RENARD};
    float xTexte = x0;
    for (Espece e : especes) {
        ecrire(std::string(nomEspece(e)) + " : " + std::to_string(stats.dernier(e)), xTexte,
               MARGE + 22.f, couleur(e));
        xTexte += largeur / 3.f;
    }
    ecrire("(chaque courbe est normalisee par son propre maximum)", x0, MARGE + 42.f,
           sf::Color(140, 140, 140), 11);

    // Cadre de la zone des courbes.
    const float y0 = HAUT_TEXTE;
    const float hauteur = m_hauteurPx - HAUT_TEXTE - MARGE;
    if (hauteur <= 0.f) {
        return;  // fenêtre trop petite pour les courbes
    }
    sf::RectangleShape cadre(sf::Vector2f(largeur, hauteur));
    cadre.setPosition(x0, y0);
    cadre.setFillColor(sf::Color::Transparent);
    cadre.setOutlineColor(CADRE);
    cadre.setOutlineThickness(1.f);
    m_fenetre.draw(cadre);

    // Une courbe par espèce sur les NB_TOURS_COURBES derniers tours.
    // Les effectifs sont très différents (herbe ~ milliers, renards ~ dizaines) :
    // avec un axe commun les renards seraient écrasés, d'où une échelle par espèce.
    const float pasX = largeur / static_cast<float>(NB_TOURS_COURBES - 1);
    for (Espece e : especes) {
        const std::vector<int>& h = stats.historique(e);
        if (h.size() < 2) {
            continue;
        }
        const std::size_t debut = h.size() > NB_TOURS_COURBES ? h.size() - NB_TOURS_COURBES : 0;
        const int maxi = std::max(1, *std::max_element(h.begin() + static_cast<long>(debut), h.end()));

        sf::VertexArray courbe(sf::LineStrip);
        for (std::size_t i = debut; i < h.size(); ++i) {
            const float px = x0 + static_cast<float>(i - debut) * pasX;
            const float py = y0 + hauteur - static_cast<float>(h[i]) * hauteur / static_cast<float>(maxi);
            courbe.append(sf::Vertex(sf::Vector2f(px, py), couleur(e)));
        }
        m_fenetre.draw(courbe);
    }
}

void AfficheurSFML::ecrire(const std::string& texte, float x, float y, sf::Color c,
                           unsigned taille) {
    if (!m_policeOk) {
        return;
    }
    sf::Text t(texte, m_police, taille);
    t.setFillColor(c);
    t.setPosition(x, y);
    m_fenetre.draw(t);
}

} // namespace eco
