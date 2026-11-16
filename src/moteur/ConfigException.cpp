#include "eco/ConfigException.hpp"

namespace eco {

ConfigException::ConfigException(const std::string& message)
    : std::runtime_error(message) {}

const char* ConfigException::what() const noexcept {
    // TODO (B) : préfixer le message, par ex. "Erreur de configuration : ..."
    return std::runtime_error::what();
}

} // namespace eco
