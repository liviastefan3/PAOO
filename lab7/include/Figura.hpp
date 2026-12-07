#pragma once

#include "IFigura.hpp"
#include "Punct.hpp"

namespace geometrie {

// Clasa abstracta: implementeaza o parte din interfata, dar nu pe toata
// (arie, perimetru, nume si clona raman pur virtuale)
class Figura : public IFigura {
public:
    explicit Figura(const Punct& centru);
    Figura(const Figura& other);
    Figura& operator=(const Figura& other) = default;
    ~Figura() override;

    // functie virtuala (NU pura): are o implementare implicita,
    // pe care subclasele o pot redefini
    virtual void afiseaza() const;

    Punct getCentru() const;

protected:
    Punct centru_;   // vizibil in subclase
};

} // namespace geometrie