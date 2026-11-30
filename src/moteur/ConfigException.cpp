/**
 * @brief Implémente l'exception dédiée aux erreurs de configuration.
 *
 * Le message reçoit un préfixe explicite et reste accessible via what().
 */
#include "eco/ConfigException.hpp"

namespace eco {

// Le préfixe est ajouté ici, dans le message stocké par runtime_error :
// il vit aussi longtemps que l'exception, donc what() peut le renvoyer sans risque.
ConfigException::ConfigException(const std::string& message)
    : std::runtime_error("Erreur de configuration : " + message) {}

const char* ConfigException::what() const noexcept {
    return std::runtime_error::what();
}

} // namespace eco
