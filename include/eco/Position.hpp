#pragma once

#include <ostream>

namespace eco {

// Coordonnées d'une case de la grille.
struct Position {
    int x = 0;
    int y = 0;

    Position operator+(const Position& autre) const;
    bool operator==(const Position& autre) const;
    bool operator!=(const Position& autre) const;
};

std::ostream& operator<<(std::ostream& os, const Position& p);

} // namespace eco
