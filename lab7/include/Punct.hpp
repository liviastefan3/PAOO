#pragma once

namespace geometrie {

class Punct {
public:
    Punct(double x = 0.0, double y = 0.0);

    double getX() const;
    double getY() const;

private:
    double x_;
    double y_;
};

} // namespace geometrie