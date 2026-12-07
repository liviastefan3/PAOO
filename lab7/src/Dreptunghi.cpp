#include "Dreptunghi.hpp"

#include <iostream>

namespace geometrie {

Dreptunghi::Dreptunghi(const Punct& centru, double latime, double inaltime)
    : Figura(centru), latime_(latime), inaltime_(inaltime) {}

double Dreptunghi::arie() const {
    return latime_ * inaltime_;
}

double Dreptunghi::perimetru() const {
    return 2 * (latime_ + inaltime_);
}

std::string Dreptunghi::nume() const {
    return latime_ == inaltime_ ? "Patrat" : "Dreptunghi";
}

Dreptunghi* Dreptunghi::clona() const {
    return new Dreptunghi(*this);
}

void Dreptunghi::afiseaza() const {
    Figura::afiseaza();   // apelam si versiunea din clasa de baza
    std::cout << "   -> laturi: " << latime_ << " x " << inaltime_ << '\n';
}

} // namespace geometrie