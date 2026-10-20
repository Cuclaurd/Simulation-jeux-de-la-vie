#pragma once

#include <string>

class Animal {
public:
    Animal(std::string name, int energy);
    virtual ~Animal() = default;

    const std::string& name() const;
    int energy() const;

protected:
    void consumeEnergy(int amount);

private:
    std::string m_name;
    int m_energy;
};
