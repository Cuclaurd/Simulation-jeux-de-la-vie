#pragma once

#include "eco/Afficheur.hpp"

namespace eco {

// Grille en caractères ANSI : '.' vert herbe, 'o' blanc lapin, 'X' rouge renard.
// Responsable : B
class AfficheurTerminal : public Afficheur {
public:
    explicit AfficheurTerminal(int pauseMs = 80);
    void afficher(const Monde& monde, const Statistiques& stats) override;

private:
    int m_pauseMs;
    bool m_premierAffichage = true;  // l'écran n'est effacé qu'au premier appel
};

} // namespace eco
