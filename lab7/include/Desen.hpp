#pragma once

#include <cstddef>
#include <ostream>
#include <string>

#include "Figura.hpp"

namespace geometrie {

// Un desen detine (ownership) un vector alocat dinamic de figuri.
// Pentru ca gestioneaza memorie, are nevoie de "regula celor 5":
// destructor, copy/move constructor, copy/move assignment.
class Desen {
public:
    explicit Desen(const std::string& nume);
    Desen(const Desen& other);                  // copy constructor
    Desen(Desen&& other) noexcept;              // move constructor
    Desen& operator=(const Desen& other);       // copy assignment
    Desen& operator=(Desen&& other) noexcept;   // move assignment
    ~Desen();

    Desen& operator+=(const Figura& f);              // adauga o copie a figurii
    const Figura& operator[](std::size_t i) const;   // acces la a i-a figura

    std::size_t marime() const;
    double arieTotala() const;

    friend std::ostream& operator<<(std::ostream& out, const Desen& d);

private:
    void elibereaza();

    std::string nume_;
    Figura** figuri_;
    std::size_t marime_;
    std::size_t capacitate_;
};

} // namespace geometrie