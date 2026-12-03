// Chapitre 12 - Exercice 5 : cent cubes, deux facons
// Compte les ordres de dessin d'une scene soumise objet par objet, puis
// instanciee, et le temps de processeur de chaque facon.

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct Groupe {
    std::string maillage;
    std::string materiau;
    long long nombre;
};

int main() {
    long long yeux = 1;
    long long m = 1;         // instances au plus par ordre
    long long coutOrdre = 0; // microsecondes par ordre
    std::cin >> yeux >> m >> coutOrdre;
    if (m < 1) {
        m = 1;
    }

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    // Groupes par maillage ET materiau, dans l'ordre d'apparition.
    std::vector<Groupe> groupes;
    long long lus = 0;
    for (long long i = 0; i < n; ++i) {
        std::string maillage;
        std::string materiau;
        if (!(std::cin >> maillage >> materiau)) {
            break;
        }
        ++lus;

        bool trouve = false;
        for (Groupe& g : groupes) {
            if (g.maillage == maillage && g.materiau == materiau) {
                ++g.nombre;
                trouve = true;
                break;
            }
        }
        if (!trouve) {
            groupes.push_back(Groupe{maillage, materiau, 1});
        }
    }

    long long sommePaquets = 0;
    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    }
    for (const Groupe& g : groupes) {
        // Nombre de paquets arrondi a l'entier superieur.
        const long long paquets = (g.nombre + m - 1) / m;
        sommePaquets += paquets;
        std::cout << "GROUPE " << g.maillage << " " << g.materiau << " " << g.nombre
                  << " ORDRES " << paquets << "\n";
    }

    // Chaque oeil soumet ses propres ordres.
    const long long unParUn = yeux * lus;
    const long long instancie = yeux * sommePaquets;
    const long long cpuUnParUn = unParUn * coutOrdre;
    const long long cpuInstancie = instancie * coutOrdre;

    std::cout << "UN_PAR_UN " << unParUn << " CPU " << cpuUnParUn << "\n";
    std::cout << "INSTANCIE " << instancie << " CPU " << cpuInstancie << "\n";
    std::cout << "GAIN " << (cpuUnParUn - cpuInstancie) << "\n";

    return 0;
}
