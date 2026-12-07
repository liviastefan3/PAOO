#include <iostream>
#include <stdexcept>
#include <utility>

#include "Cerc.hpp"
#include "Desen.hpp"
#include "Dreptunghi.hpp"
#include "Punct.hpp"
#include "Triunghi.hpp"
#include "Util.hpp"
namespace grafica {
// alt namespace, cu o functie care are acelasi nume ca una din geometrie::util
void afiseazaTitlu(const std::string& titlu) {
    std::cout << "[grafica] " << titlu << '\n';
}
} // namespace grafica

void demoNamespaces() {
    // 1. Numele complet, cu operatorul ::
    geometrie::util::afiseazaTitlu("1. Namespaces");
    geometrie::Punct p(3.0, 4.0);
    std::cout << "Punct: (" << p.getX() << ", " << p.getY() << ")\n";

    // 2. using pentru un singur membru
    using geometrie::util::PI;
    std::cout << "PI = " << PI << '\n';

    // 3. using namespace: toti membrii devin vizibili (doar in acest bloc)
    {
        using namespace geometrie;
        Punct q(1.0, 2.0);
        std::cout << "Punct q: (" << q.getX() << ", " << q.getY() << ")\n";
    }

    // 4. Alias de namespace
    namespace gu = geometrie::util;
    std::cout << "numarObiecte = " << gu::numarObiecte << '\n';

    // 5. Acelasi nume in namespace-uri diferite: nu exista conflict
    grafica::afiseazaTitlu("functia din namespace-ul grafica");
}

void demoMostenire() {
    geometrie::util::afiseazaTitlu("2. Mostenire si functii virtuale");
    using namespace geometrie;

    // Figura f(Punct(0, 0));   // EROARE: Figura este abstracta
    // IFigura i;               // EROARE: IFigura este o interfata (abstracta)

    // pointeri la clasa de baza catre obiecte din subclase
    Figura* figuri[] = {
        new Cerc(Punct(0, 0), 1.0),
        new Dreptunghi(Punct(2, 3), 4.0, 5.0),
        new Dreptunghi(Punct(1, 1), 2.0, 2.0),
        new Triunghi(Punct(5, 5), 3.0, 4.0, 5.0)
    };

    std::cout << "Obiecte create: " << util::numarObiecte << "\n\n";

    // late binding: se apeleaza functia din tipul REAL al obiectului
    for (Figura* f : figuri) {
        f->afiseaza();
    }

    // apel prin referinta la clasa de baza
    std::cout << "\nPrin referinta la interfata IFigura:\n";
    const IFigura& ref = *figuri[3];
    std::cout << ref.nume() << " are aria " << ref.arie() << '\n';

    // delete printr-un pointer la baza: sigur datorita destructorului virtual
    for (Figura* f : figuri) {
        delete f;
    }
    std::cout << "Obiecte ramase dupa delete: " << util::numarObiecte << '\n';
}

void demoOperatori() {
    geometrie::util::afiseazaTitlu("3. Supraincarcarea operatorilor");
    using namespace geometrie;

    // --- operatori pe Punct ---
    Punct a(1, 2), b(3, 4);
    std::cout << "a = " << a << ", b = " << b << '\n';   // operator<<
    std::cout << "a + b = " << a + b << '\n';            // a.operator+(b)
    std::cout << "b - a = " << b - a << '\n';            // b.operator-(a)
    std::cout << "2 * a = " << 2 * a << '\n';            // operator*(2, a) - friend
    std::cout << "a == b ? " << (a == b ? "da" : "nu") << '\n';
    a += b;                                              // a.operator+=(b)
    std::cout << "dupa a += b, a = " << a << '\n';

    // --- operatori pe Desen ---
    std::cout << '\n';
    Desen d1("D1");
    d1 += Cerc(Punct(0, 0), 1);                          // operator+=
    d1 += Dreptunghi(Punct(2, 2), 3, 4);
    std::cout << d1 << '\n';
    std::cout << "d1[1] este un " << d1[1].nume() << '\n'; // operator[]

    // copy assignment
    std::cout << '\n';
    Desen d2("D2");
    d2 += Triunghi(Punct(1, 1), 3, 4, 5);
    d2 = d1;                                             // d2.operator=(d1)
    d1 += Cerc(Punct(9, 9), 2);                          // modificam doar d1
    std::cout << d1 << '\n';
    std::cout << d2 << "   <- d2 nu s-a schimbat (copie deep)\n";

    // auto-atribuire
    std::cout << '\n';
    d2 = d2;

    // move assignment
    std::cout << '\n';
    Desen d3("D3");
    d3 = std::move(d1);                                  // d3.operator=(std::move(d1))
    std::cout << d3 << '\n';
    std::cout << "d1 are acum " << d1.marime() << " figuri (resursele au fost mutate)\n";

    // copy si move constructor (pentru comparatie)
    std::cout << '\n';
    Desen d4 = d3;                                       // copy constructor
    Desen d5 = std::move(d4);                            // move constructor
    std::cout << d5 << '\n';

    // operator[] cu index invalid
    try {
        d5[100];
    } catch (const std::out_of_range& e) {
        std::cout << "Exceptie prinsa: " << e.what() << '\n';
    }

    std::cout << "\nFiguri in memorie inainte de iesirea din functie: "
              << util::numarObiecte << '\n';
}

int main() {
    demoNamespaces();
    demoMostenire();
    demoOperatori();
    std::cout << "Figuri in memorie la final: " << geometrie::util::numarObiecte << '\n';
    return 0;
}