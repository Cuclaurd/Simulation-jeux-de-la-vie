/**
 * @brief Implémente l'affichage de la simulation dans le terminal.
 *
 * L'afficheur conserve le délai entre deux rafraîchissements. Le dessin de la
 * grille et la temporisation restent à compléter.
 */
#include "eco/AfficheurTerminal.hpp"

#include "eco/Monde.hpp"
#include "eco/Statistiques.hpp"

namespace eco {

AfficheurTerminal::AfficheurTerminal(int pauseMs) : m_pauseMs(pauseMs) {}

void AfficheurTerminal::afficher(const Monde& /*monde*/, const Statistiques& /*stats*/) {
    // TODO (B) : effacer l'écran ("\033[2J\033[H"), dessiner la grille en ANSI,
    // afficher le numéro du tour et les effectifs, puis pause de m_pauseMs ms
}

} // namespace eco
