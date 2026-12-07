#include "Punct.hpp"

namespace geometrie {

Punct::Punct(double x, double y) : x_(x), y_(y) {}

double Punct::getX() const { return x_; }
double Punct::getY() const { return y_; }

Punct Punct::operator+(const Punct& p) const {
    return Punct(x_ + p.x_, y_ + p.y_);
}

Punct Punct::operator-(const Punct& p) const {
    return Punct(x_ - p.x_, y_ - p.y_);
}

Punct& Punct::operator+=(const Punct& p) {
    x_ += p.x_;
    y_ += p.y_;
    return *this;
}

bool Punct::operator==(const Punct& p) const {
    return x_ == p.x_ && y_ == p.y_;
}

bool Punct::operator!=(const Punct& p) const {
    return !(*this == p);
}

Punct operator*(double k, const Punct& p) {
    return Punct(k * p.x_, k * p.y_);   // friend: are acces la x_ si y_
}

std::ostream& operator<<(std::ostream& out, const Punct& p) {
    out << '(' << p.x_ << ", " << p.y_ << ')';
    return out;
}

} // namespace geometrie