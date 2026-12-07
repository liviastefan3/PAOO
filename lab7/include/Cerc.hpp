#pragma once

#include "Figura.hpp"

namespace geometrie {

class Cerc : public Figura {
public:
    Cerc(const Punct& centru, double raza);

    double arie() const override;
    double perimetru() const override;
    std::string nume() const override;
    Cerc* clona() const override;

private:
    double raza_;
};

} // namespace geometrie