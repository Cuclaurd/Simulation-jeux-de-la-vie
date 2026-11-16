#pragma once

namespace eco {

enum class Espece { HERBE, LAPIN, RENARD };

// Nom lisible ("herbe", "lapin", "renard") : affichage, CSV, clés de config.
const char* nomEspece(Espece e);

} // namespace eco
