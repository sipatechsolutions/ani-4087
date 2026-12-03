// Chapitre 12 - Exercice 7 : les interrupteurs
// Classe les postes d'un rendu par leur cout, mesure en coupant un seul
// poste a la fois.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct Poste {
    std::string nom;
    long long cout;
};

int main() {
    long long tout = 0;
    long long n = 0;
    std::cin >> tout >> n;
    if (n < 0) {
        n = 0;
    }

    std::vector<Poste> postes;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long t = 0;
        if (!(std::cin >> nom >> t)) {
            break;
        }
        // Le cout peut etre negatif : couper ce poste fait perdre du temps.
        postes.push_back(Poste{nom, tout - t});
    }

    // Du plus cher au moins cher ; a cout egal, ordre de l'entree.
    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste& p1, const Poste& p2) { return p1.cout > p2.cout; });

    long long total = 0;
    for (std::size_t i = 0; i < postes.size(); ++i) {
        std::cout << (i + 1) << " " << postes[i].nom << " " << postes[i].cout << "\n";
        total += postes[i].cout;
    }

    std::cout << "TOTAL " << total << "\n";
    std::cout << "RESTE " << (tout - total) << "\n";
    return 0;
}
