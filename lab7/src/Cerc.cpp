#include "Cerc.hpp"
#include "Util.hpp"

namespace geometrie {

Cerc::Cerc(const Punct& centru, double raza) : Figura(centru), raza_(raza) {}

double Cerc::arie() const {
    return util::PI * raza_ * raza_;
}

double Cerc::perimetru() const {
    return 2 * util::PI * raza_;
}

std::string Cerc::nume() const {
    return "Cerc";
}

Cerc* Cerc::clona() const {
    return new Cerc(*this);
}

} // namespace geometrie