#pragma once

#include "Figura.hpp"

namespace geometrie {

class Dreptunghi : public Figura {
public:
    Dreptunghi(const Punct& centru, double latime, double inaltime);

    double arie() const override;
    double perimetru() const override;
    std::string nume() const override;
    Dreptunghi* clona() const override;

    // redefineste functia virtuala afiseaza() din Figura
    void afiseaza() const override;

private:
    double latime_;
    double inaltime_;
};

} // namespace geometrie