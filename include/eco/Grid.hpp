#pragma once

#include <vector>

#include "eco/Position.hpp"

namespace eco {

// Grille 2D générique en tore : (largeur, y) == (0, y), (-1, y) == (largeur-1, y).
// Template : tout le code reste dans ce .hpp.
// Responsable : A
template <typename T>
class Grid {
public:
    Grid(int /*largeur*/, int /*hauteur*/, const T& /*valeurInitiale*/ = T()) {
        // TODO (A) : initialiser les dimensions et remplir m_cases
    }

    int largeur() const { return m_largeur; }
    int hauteur() const { return m_hauteur; }

    // Ramène une position quelconque dans la grille (gestion du tore).
    Position normaliser(Position p) const {
        // TODO (A)
        return p;
    }

    T& operator()(int x, int y) {
        // TODO (A) : appliquer le tore, puis indexer m_cases
        return m_cases[static_cast<std::size_t>(y * m_largeur + x)];
    }
    const T& operator()(int x, int y) const {
        // TODO (A)
        return m_cases[static_cast<std::size_t>(y * m_largeur + x)];
    }
    T& operator()(Position p) { return (*this)(p.x, p.y); }
    const T& operator()(Position p) const { return (*this)(p.x, p.y); }

    // Les 8 cases voisines (déjà normalisées).
    std::vector<Position> voisins(Position /*p*/) const {
        // TODO (A)
        return {};
    }

private:
    int m_largeur = 0;
    int m_hauteur = 0;
    std::vector<T> m_cases;
};

} // namespace eco
