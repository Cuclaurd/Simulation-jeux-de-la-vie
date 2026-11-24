#include "eco/AfficheurTerminal.hpp"

#include <chrono>
#include <iostream>
#include <sstream>
#include <thread>

#include "eco/Monde.hpp"
#include "eco/Statistiques.hpp"

namespace eco {

namespace {

// Codes ANSI
const char* const RESET  = "\033[0m";
const char* const GRAS   = "\033[1m";
const char* const VERT   = "\033[32m";
const char* const BLANC  = "\033[97m";
const char* const ROUGE  = "\033[91m";
const char* const EFFACE = "\033[2J";  // efface tout l'écran
const char* const HAUT   = "\033[H";   // curseur en haut à gauche
const char* const FIN_LIGNE = "\033[K";  // efface la fin de la ligne

// Couleur et symbole d'une espèce (même légende partout)
const char* couleur(Espece e) {
    switch (e) {
        case Espece::HERBE:  return VERT;
        case Espece::LAPIN:  return BLANC;
        case Espece::RENARD: return ROUGE;
    }
    return RESET;
}

char symbole(Espece e) {
    switch (e) {
        case Espece::HERBE:  return '.';
        case Espece::LAPIN:  return 'o';
        case Espece::RENARD: return 'X';
    }
    return '?';
}

// Évolution depuis le tour précédent : "+3", "-12", "=".
std::string variation(const Statistiques& stats, Espece e) {
    const std::vector<int>& h = stats.historique(e);
    if (h.size() < 2) {
        return "";
    }
    const int d = h.back() - h[h.size() - 2];
    if (d == 0) {
        return "(=)";
    }
    return d > 0 ? "(+" + std::to_string(d) + ")" : "(" + std::to_string(d) + ")";
}

} // namespace

AfficheurTerminal::AfficheurTerminal(int pauseMs) : m_pauseMs(pauseMs) {}

void AfficheurTerminal::afficher(const Monde& monde, const Statistiques& stats) {
    const Grid<Herbe*>& sol = monde.sol();
    const Grid<Animal*>& animaux = monde.animaux();

    // On construit toute l'image dans un tampon puis on l'écrit d'un coup :
    // évite le scintillement d'un affichage caractère par caractère.
    std::ostringstream image;

    // Premier appel : on efface l'écran. Ensuite on se contente de ramener le
    // curseur en haut et de réécrire par-dessus (pas de clignotement).
    if (m_premierAffichage) {
        image << EFFACE;
        m_premierAffichage = false;
    }
    image << HAUT;

    image << GRAS << "EcoSim" << RESET << "  -  tour " << monde.numeroTour() << FIN_LIGNE
          << '\n';

    // Grille : un animal masque l'herbe de sa case.
    for (int y = 0; y < sol.hauteur(); ++y) {
        const char* couleurCourante = nullptr;
        for (int x = 0; x < sol.largeur(); ++x) {
            const Animal* animal = animaux(x, y);
            const Herbe* herbe = sol(x, y);

            const char* c = RESET;
            char s = ' ';
            if (animal != nullptr && animal->estVivant()) {
                c = couleur(animal->espece());
                s = symbole(animal->espece());
            } else if (herbe != nullptr) {
                c = couleur(Espece::HERBE);
                s = symbole(Espece::HERBE);
            }

            // On n'émet un code couleur que lorsqu'elle change (sortie plus légère).
            if (c != couleurCourante) {
                image << c;
                couleurCourante = c;
            }
            image << s;
        }
        image << RESET << '\n';
    }

    // Effectifs et légende
    for (Espece e : {Espece::HERBE, Espece::LAPIN, Espece::RENARD}) {
        image << couleur(e) << GRAS << symbole(e) << RESET << ' ' << nomEspece(e) << " : "
              << stats.dernier(e) << ' ' << variation(stats, e) << FIN_LIGNE << '\n';
    }

    std::cout << image.str() << std::flush;

    if (m_pauseMs > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(m_pauseMs));
    }
}

} // namespace eco
