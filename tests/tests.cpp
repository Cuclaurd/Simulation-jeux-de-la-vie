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
    // TODO (A) : tore (x = -1, x = largeur), voisins() renvoie 8 cases
}

int main() {
    testPosition();
    testGrid();
    std::cout << "Tous les tests passent\n";
    return 0;
}
