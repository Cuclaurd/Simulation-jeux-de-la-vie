#pragma once

#include "eco/Organisme.hpp"

namespace eco {

// Ce qui est commun aux animaux. Classe abstraite.
// agir() enchaîne : vieillir -> manger -> se déplacer -> se reproduire.
// Responsable : A
class Animal : public Organisme {
public:
    Animal(Position pos, int energie);

    void agir(Monde& monde) override;
    int energie() const;

    virtual bool peutManger(const Organisme& cible) const = 0;
    virtual Animal* creerPetit(Position pos) const = 0;

protected:
    void gagnerEnergie(int quantite);
    void perdreEnergie(int quantite);

private:
    int m_energie;
};

} // namespace eco
