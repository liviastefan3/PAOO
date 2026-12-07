#include "Punct.hpp"

namespace geometrie {

Punct::Punct(double x, double y) : x_(x), y_(y) {}

double Punct::getX() const { return x_; }
double Punct::getY() const { return y_; }

} // namespace geometrie