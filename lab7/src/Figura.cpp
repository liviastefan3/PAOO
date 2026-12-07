#include "Figura.hpp"
#include "Util.hpp"

#include <iostream>

namespace geometrie {

Figura::Figura(const Punct& centru) : centru_(centru) {
    ++util::numarObiecte;
}

Figura::Figura(const Figura& other) : centru_(other.centru_) {
    ++util::numarObiecte;
}

Figura::~Figura() {
    --util::numarObiecte;
}

void Figura::afiseaza() const {
    std::cout << nume()
              << " cu centrul in (" << centru_.getX() << ", " << centru_.getY() << ")"
              << " | arie = " << arie()
              << " | perimetru = " << perimetru() << '\n';
}

Punct Figura::getCentru() const {
    return centru_;
}

} // namespace geometrie