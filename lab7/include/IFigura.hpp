#pragma once

#include <string>

namespace geometrie {

// Interfata: doar functii pur virtuale + destructor virtual
class IFigura {
public:
    virtual double arie() const = 0;
    virtual double perimetru() const = 0;
    virtual std::string nume() const = 0;
    virtual IFigura* clona() const = 0;

    virtual ~IFigura() = default;
};

} // namespace geometrie