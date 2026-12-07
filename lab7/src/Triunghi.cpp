#include "Triunghi.hpp"

#include <cmath>

namespace geometrie {

Triunghi::Triunghi(const Punct& centru, double a, double b, double c)
    : Figura(centru), a_(a), b_(b), c_(c) {}

double Triunghi::arie() const {
    // formula lui Heron
    double s = perimetru() / 2;
    return std::sqrt(s * (s - a_) * (s - b_) * (s - c_));
}

double Triunghi::perimetru() const {
    return a_ + b_ + c_;
}

std::string Triunghi::nume() const {
    return "Triunghi";
}

Triunghi* Triunghi::clona() const {
    return new Triunghi(*this);
}

} // namespace geometrie