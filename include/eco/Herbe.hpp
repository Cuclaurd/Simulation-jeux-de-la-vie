#pragma once

#include "eco/Organisme.hpp"
namespace eco {

class Herbe : public Organisme {
public:
    explicit Herbe(Position pos);

    void agir(Monde& monde) override; 
    Espece espece() const override;
};

} // namespace eco
