#include "eco/Config.hpp"

namespace eco {

void Config::charger(const std::string& /*fichier*/) {
    // TODO (B) : lire les lignes "cle = valeur", ignorer '#' et les lignes vides,
    // lancer ConfigException (fichier absent, ligne mal formée, valeur hors bornes)
}

bool Config::contient(const std::string& cle) const {
    return m_valeurs.count(cle) > 0;
}

void Config::set(const std::string& cle, double valeur) {
    m_valeurs[cle] = valeur;
}

} // namespace eco
