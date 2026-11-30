/**
 * @brief Regroupe les tests unitaires des positions et de la grille.
 *
 * Les assertions vérifient les opérations sur les positions et le
 * comportement torique de la grille.
 */
#include <cassert>
#include <iostream>

#include "eco/Grid.hpp"
#include "eco/Position.hpp"

using namespace eco;

static void testPosition() {
    Position a{1, 2};
    Position b{3, 4};
    assert((a + b == Position{4, 6}));
    assert(a != b);
}

static void testGrid() {
    Grid<int> grille(3, 3, 5);

    assert(grille.largeur() == 3);
    assert(grille.hauteur() == 3);
    for (int y = 0; y < grille.hauteur(); ++y) {
        for (int x = 0; x < grille.largeur(); ++x) {
            assert(grille(x, y) == 5);
        }
    }

    grille(-1, 1) = 7;
    assert(grille(2, 1) == 7);
    grille(3, 1) = 8;
    assert(grille(0, 1) == 8);
    grille(-1, -1) = 9;
    assert(grille(Position{2, 2}) == 9);
    assert((grille.normaliser(Position{-1, 3}) == Position{2, 0}));

    const Grid<int>& grilleConst = grille;
    assert(grilleConst(0, 1) == 8);
    assert(grilleConst(Position{2, 2}) == 9);

    const std::vector<Position> voisins = grille.voisins(Position{0, 0});
    const std::vector<Position> voisinsAttendus{
        {2, 2}, {0, 2}, {1, 2}, {2, 0},
        {1, 0}, {2, 1}, {0, 1}, {1, 1}
    };
    assert(voisins.size() == 8);
    assert(voisins == voisinsAttendus);
}

int main() {
    testPosition();
    testGrid();
    std::cout << "Tous les tests passent\n";
    return 0;
}
