#include "eco/Position.hpp"

namespace eco {

Position Position::operator+(const Position& autre) const {
    return {x + autre.x, y + autre.y};
}

bool Position::operator==(const Position& autre) const {
    return x == autre.x && y == autre.y;
}

bool Position::operator!=(const Position& autre) const {
    return !(*this == autre);
}

std::ostream& operator<<(std::ostream& os, const Position& p) {
    os << '(' << p.x << ", " << p.y << ')';
    return os;
}

} // namespace eco
