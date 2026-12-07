#pragma once

#include <ostream>

namespace geometrie {

class Punct {
public:
    Punct(double x = 0.0, double y = 0.0);

    double getX() const;
    double getY() const;

    // operatori membri
    Punct operator+(const Punct& p) const;
    Punct operator-(const Punct& p) const;
    Punct& operator+=(const Punct& p);
    bool operator==(const Punct& p) const;
    bool operator!=(const Punct& p) const;

    // operatori friend (operandul din stanga NU este un Punct)
    friend Punct operator*(double k, const Punct& p);
    friend std::ostream& operator<<(std::ostream& out, const Punct& p);

private:
    double x_;
    double y_;
};

} // namespace geometrie