#include <iostream>
#include <string>

#include "Punct.hpp"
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
    gu::numarObiecte = 5;
    std::cout << "numarObiecte = " << gu::numarObiecte << '\n';

    // 5. Acelasi nume in namespace-uri diferite: nu exista conflict
    grafica::afiseazaTitlu("functia din namespace-ul grafica");
}

int main() {
    demoNamespaces();
    return 0;
}