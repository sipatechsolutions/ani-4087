// Chapitre 12 - Exercice 10 : le programme qui attend
// Applique la table de decision de la performance a plusieurs series de
// mesures, y compris quand le programme ne fait qu'attendre.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Valeur a la place (n - 1) / 2 de la colonne triee.
long long mediane(std::vector<long long> colonne) {
    if (colonne.empty()) {
        return 0;
    }
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

int main() {
    long long budget = 0;
    long long r = 0;
    std::cin >> budget >> r;
    if (r <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (long long s = 0; s < r; ++s) {
        std::string nom;
        long long n = 0;
        if (!(std::cin >> nom >> n)) {
            break;
        }

        std::vector<long long> g;
        std::vector<long long> c;
        std::vector<long long> intervalles;
        for (long long i = 0; i < n; ++i) {
            long long vg = 0;
            long long vc = 0;
            long long vi = 0;
            std::cin >> vg >> vc >> vi;
            g.push_back(vg);
            c.push_back(vc);
            intervalles.push_back(vi);
        }

        const long long mg = mediane(g);
        const long long mc = mediane(c);
        const long long mi = mediane(intervalles);

        // La cadence vient de l'intervalle entre deux images.
        const long long cadence = (mi > 0) ? 1000000 / mi : 0;

        // Un temps est grand quand deux fois sa mediane depasse le budget.
        const bool carteGrande = 2 * mg > budget;
        const bool processeurGrand = 2 * mc > budget;

        std::string verdict;
        if (carteGrande && processeurGrand) {
            verdict = "LES_DEUX";
        } else if (carteGrande) {
            verdict = "CARTE";
        } else if (processeurGrand) {
            verdict = "PROCESSEUR";
        } else if (mi > budget) {
            verdict = "ATTENTE";
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        std::cout << nom << " GPU " << mg << " CPU " << mc << " INTERVALLE " << mi
                  << " CADENCE " << cadence << " " << verdict << "\n";
    }

    return 0;
}
