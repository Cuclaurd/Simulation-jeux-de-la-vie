#pragma once

#include <map>
#include <string>

#include "eco/ConfigException.hpp"

namespace eco {

// Paramètres lus depuis un fichier "cle = valeur".
// Responsable : B
class Config {
public:
    Config() = default;

    // Lance ConfigException si le fichier ne s'ouvre pas, si une ligne est mal
    // formée (avec son numéro) ou si une valeur est hors bornes.
    void charger(const std::string& fichier);

    bool contient(const std::string& cle) const;
    void set(const std::string& cle, double valeur);  // pratique pour les tests

    // Lance ConfigException si la clé est absente.
    template <typename T>
    T get(const std::string& cle) const {
        auto it = m_valeurs.find(cle);
        if (it == m_valeurs.end()) {
            throw ConfigException("clé absente : " + cle);
        }
        return static_cast<T>(it->second);  // la map stocke des double
    }

private:
    std::map<std::string, double> m_valeurs;
};

} // namespace eco
