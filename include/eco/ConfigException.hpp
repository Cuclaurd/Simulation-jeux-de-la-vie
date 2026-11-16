#pragma once

#include <stdexcept>
#include <string>

namespace eco {

// Erreur de configuration : fichier absent, ligne mal formée, clé manquante,
// valeur hors bornes.
// Responsable : B
class ConfigException : public std::runtime_error {
public:
    explicit ConfigException(const std::string& message);
    const char* what() const noexcept override;
};

} // namespace eco
