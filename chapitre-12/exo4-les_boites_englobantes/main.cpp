// Chapitre 12 - Exercice 4 : les boites englobantes
// Elimine les objets hors du champ d'une camera par leurs boites englobantes,
// avec des boites justes, puis avec des boites restees a l'origine.

#include <cstddef>
#include <iostream>
#include <vector>

struct Vue {
    long long cx;
    long long cz;
    int k;
};

struct Objet {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

// Vrai si la boite [x0, x1] x [z0, z1] est entierement dehors d'un meme bord.
bool estEliminee(long long x0, long long x1, long long z0, long long z1,
                 const Vue& vue, long long f) {
    const long long coinsX[4] = {x0, x1, x0, x1};
    const long long coinsZ[4] = {z0, z0, z1, z1};

    bool dehorsDroit = true;
    bool dehorsGauche = true;
    bool dehorsFond = true;

    for (int i = 0; i < 4; ++i) {
        // D'abord retrancher la position de la camera...
        const long long dx = coinsX[i] - vue.cx;
        const long long dz = coinsZ[i] - vue.cz;

        // ... puis tourner de k quarts de tour.
        long long x = dx;
        long long z = dz;
        if (vue.k == 1) {
            x = dz;
            z = -dx;
        } else if (vue.k == 2) {
            x = -dx;
            z = -dz;
        } else if (vue.k == 3) {
            x = -dz;
            z = dx;
        }

        // Un coin pose exactement sur un bord est dedans.
        if (!(x + z > 0)) {
            dehorsDroit = false;
        }
        if (!(z - x > 0)) {
            dehorsGauche = false;
        }
        if (!(z < -f)) {
            dehorsFond = false;
        }
    }

    return dehorsDroit || dehorsGauche || dehorsFond;
}

int main() {
    long long f = 0;
    long long nbVues = 0;
    std::cin >> f >> nbVues;
    if (nbVues < 0) {
        nbVues = 0;
    }

    std::vector<Vue> vues;
    for (long long j = 0; j < nbVues; ++j) {
        Vue vue{0, 0, 0};
        std::cin >> vue.cx >> vue.cz >> vue.k;
        vue.k = ((vue.k % 4) + 4) % 4;
        vues.push_back(vue);
    }

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }
    std::vector<Objet> objets;
    for (long long i = 0; i < n; ++i) {
        Objet o{0, 0, 0, 0};
        if (!(std::cin >> o.x >> o.z >> o.hx >> o.hz)) {
            break;
        }
        objets.push_back(o);
    }

    if (vues.empty()) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    for (std::size_t j = 0; j < vues.size(); ++j) {
        long long justeElimines = 0;
        long long oubliElimines = 0;

        for (const Objet& o : objets) {
            // Boite juste : dans l'espace du monde.
            if (estEliminee(o.x - o.hx, o.x + o.hx, o.z - o.hz, o.z + o.hz, vues[j], f)) {
                ++justeElimines;
            }
            // Boite oubliee : la position de l'objet n'a pas ete ajoutee.
            if (estEliminee(-o.hx, o.hx, -o.hz, o.hz, vues[j], f)) {
                ++oubliElimines;
            }
        }

        const long long total = static_cast<long long>(objets.size());
        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << justeElimines
                  << " DESSINES " << (total - justeElimines) << "\n";
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << oubliElimines
                  << " DESSINES " << (total - oubliElimines) << "\n";
    }

    return 0;
}
