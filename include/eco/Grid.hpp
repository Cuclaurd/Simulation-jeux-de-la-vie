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
    Grid(int largeur, int hauteur, const T& valeurInitiale) {
        for (int y = 0; y < hauteur; ++y) {
            for (int x = 0; x < largeur; ++x) {
                m_cases.push_back(valeurInitiale);
            }
        }
        m_largeur = largeur;
        m_hauteur = hauteur;
    }

    int largeur() const { return m_largeur; }
    int hauteur() const { return m_hauteur; }

    // Ramène une position quelconque dans la grille (gestion du tore).
    Position normaliser(Position p) const {
        p.x %= m_largeur;
        p.y %= m_hauteur;
        if (p.x < 0) {
            p.x += m_largeur;
        }
        if (p.y < 0) {
            p.y += m_hauteur;
        }
        return p;
    }

    T& operator()(int x, int y) {
        Position p = normaliser(Position{x, y});
        x = p.x;
        y = p.y;
        return m_cases[static_cast<std::size_t>(y * m_largeur + x)];
    }
    const T& operator()(int x, int y) const {
        Position p = normaliser(Position{x, y});
        x = p.x;
        y = p.y;
        return m_cases[static_cast<std::size_t>(y * m_largeur + x)];
    }
    T& operator()(Position p) { return (*this)(p.x, p.y); }
    const T& operator()(Position p) const { return (*this)(p.x, p.y); }

    // Les 8 cases voisines (déjà normalisées).
    std::vector<Position> voisins(Position p) const {
        std::vector<Position> positions;

        positions.push_back(normaliser({p.x - 1, p.y - 1}));
        positions.push_back(normaliser({p.x,     p.y - 1}));
        positions.push_back(normaliser({p.x + 1, p.y - 1}));
        positions.push_back(normaliser({p.x - 1, p.y}));
        positions.push_back(normaliser({p.x + 1, p.y}));
        positions.push_back(normaliser({p.x - 1, p.y + 1}));
        positions.push_back(normaliser({p.x,     p.y + 1}));
        positions.push_back(normaliser({p.x + 1, p.y + 1}));

        return positions;
    }

private:
    int m_largeur = 0;
    int m_hauteur = 0;
    std::vector<T> m_cases;
};

} // namespace eco
