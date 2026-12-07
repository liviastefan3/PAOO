#include <iostream>

#include "Cerc.hpp"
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

int main() {
    demoNamespaces();
    demoMostenire();
    return 0;
}