#include "eco/Espece.hpp"

namespace eco {

const char* nomEspece(Espece e) {
    switch (e) {
        case Espece::HERBE:  return "herbe";
        case Espece::LAPIN:  return "lapin";
        case Espece::RENARD: return "renard";
    }
    return "?";
}

} // namespace eco
