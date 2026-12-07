#pragma once

#include "Figura.hpp"

namespace geometrie {

class Triunghi : public Figura {
public:
    Triunghi(const Punct& centru, double a, double b, double c);

    double arie() const override;
    double perimetru() const override;
    std::string nume() const override;
    Triunghi* clona() const override;

    // NU redefineste afiseaza() -> se foloseste versiunea mostenita din Figura

private:
    double a_, b_, c_;
};

} // namespace geometrie