#include "Desen.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace geometrie {

Desen::Desen(const std::string& nume)
    : nume_(nume), figuri_(nullptr), marime_(0), capacitate_(0) {}

// copy constructor: copie "deep" (fiecare figura este clonata)
Desen::Desen(const Desen& other)
    : nume_(other.nume_ + " (copie)"),
      figuri_(other.capacitate_ ? new Figura*[other.capacitate_] : nullptr),
      marime_(other.marime_),
      capacitate_(other.capacitate_) {
    for (std::size_t i = 0; i < marime_; ++i) {
        figuri_[i] = other.figuri_[i]->clona();
    }
    std::cout << "[copy constructor] " << nume_ << '\n';
}

// move constructor: "fura" resursele lui other, fara sa copieze nimic
Desen::Desen(Desen&& other) noexcept
    : nume_(std::move(other.nume_)),
      figuri_(other.figuri_),
      marime_(other.marime_),
      capacitate_(other.capacitate_) {
    other.figuri_ = nullptr;
    other.marime_ = 0;
    other.capacitate_ = 0;
    std::cout << "[move constructor] " << nume_ << '\n';
}

// copy assignment
Desen& Desen::operator=(const Desen& other) {
    std::cout << "[copy assignment] " << nume_ << " = " << other.nume_ << '\n';

    if (this == &other) {          // protectie la auto-atribuire (d = d)
        std::cout << "   auto-atribuire: nu facem nimic\n";
        return *this;
    }

    // 1. construim intai copia noua (daca new arunca, *this ramane neschimbat)
    Figura** noi = other.capacitate_ ? new Figura*[other.capacitate_] : nullptr;
    for (std::size_t i = 0; i < other.marime_; ++i) {
        noi[i] = other.figuri_[i]->clona();
    }

    // 2. eliberam vechile resurse
    elibereaza();

    // 3. preluam copia
    figuri_ = noi;
    marime_ = other.marime_;
    capacitate_ = other.capacitate_;
    return *this;                  // returnam *this prin referinta
}

// move assignment
Desen& Desen::operator=(Desen&& other) noexcept {
    std::cout << "[move assignment] " << nume_ << " = " << other.nume_ << '\n';

    if (this == &other) {
        return *this;
    }

    elibereaza();                  // eliberam ce aveam

    figuri_ = other.figuri_;       // preluam resursele lui other
    marime_ = other.marime_;
    capacitate_ = other.capacitate_;

    other.figuri_ = nullptr;       // other ramane gol, dar valid
    other.marime_ = 0;
    other.capacitate_ = 0;
    return *this;
}

Desen::~Desen() {
    elibereaza();
}

void Desen::elibereaza() {
    for (std::size_t i = 0; i < marime_; ++i) {
        delete figuri_[i];
    }
    delete[] figuri_;
    figuri_ = nullptr;
    marime_ = 0;
    capacitate_ = 0;
}

Desen& Desen::operator+=(const Figura& f) {
    if (marime_ == capacitate_) {  // nu mai e loc: dublam capacitatea
        std::size_t nouaCapacitate = capacitate_ ? capacitate_ * 2 : 2;
        Figura** nou = new Figura*[nouaCapacitate];
        for (std::size_t i = 0; i < marime_; ++i) {
            nou[i] = figuri_[i];
        }
        delete[] figuri_;
        figuri_ = nou;
        capacitate_ = nouaCapacitate;
    }
    figuri_[marime_++] = f.clona();
    return *this;
}

const Figura& Desen::operator[](std::size_t i) const {
    if (i >= marime_) {
        throw std::out_of_range("index invalid in Desen");
    }
    return *figuri_[i];
}

std::size_t Desen::marime() const {
    return marime_;
}

double Desen::arieTotala() const {
    double total = 0;
    for (std::size_t i = 0; i < marime_; ++i) {
        total += figuri_[i]->arie();
    }
    return total;
}

std::ostream& operator<<(std::ostream& out, const Desen& d) {
    out << "Desen \"" << d.nume_ << "\" cu " << d.marime_ << " figuri";
    for (std::size_t i = 0; i < d.marime_; ++i) {
        out << "\n   " << i << ": " << d.figuri_[i]->nume()
            << " in " << d.figuri_[i]->getCentru()
            << ", arie " << d.figuri_[i]->arie();
    }
    return out;
}

} // namespace geometrie