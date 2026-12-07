#include <iostream>
#include "Punct.hpp"

int main() {
    geometrie::Punct p(3.0, 4.0);
    std::cout << "Punct: (" << p.getX() << ", " << p.getY() << ")\n";
    return 0;
}