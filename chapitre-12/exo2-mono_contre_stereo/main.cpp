// Chapitre 12 - Exercice 2 : mono contre stereo
// Calcule le cout d'une image pour un oeil, puis pour deux, en ne doublant
// que les taches qui dependent du point de vue.

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    long long mono = 0;    // une image pour un seul oeil
    long long stereo = 0;  // une stereo bien ecrite
    std::vector<std::string> doublent;  // taches V, dans l'ordre de l'entree

    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long cout_tache = 0;
        std::string point_de_vue;
        if (!(std::cin >> nom >> cout_tache >> point_de_vue)) {
            break;
        }

        mono += cout_tache;
        if (point_de_vue == "V") {
            // Depend du point de vue : une fois par oeil.
            stereo += 2 * cout_tache;
            doublent.push_back(nom);
        } else {
            // Une seule fois par trame.
            stereo += cout_tache;
        }
    }

    const long long naif = 2 * mono;
    const long long economie = naif - stereo;

    std::cout << "MONO " << mono << "\n";
    std::cout << "STEREO " << stereo << "\n";

    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        // Calcul sur 128 bits pour que STEREO x 100 ne deborde pas.
        const __int128 rapport = static_cast<__int128>(stereo) * 100 / mono;
        std::cout << "RAPPORT " << static_cast<long long>(rapport) << "\n";
    }

    std::cout << "NAIF " << naif << "\n";
    std::cout << "ECONOMIE " << economie << "\n";

    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    } else {
        for (std::size_t i = 0; i < doublent.size(); ++i) {
            std::cout << " " << doublent[i];
        }
    }
    std::cout << "\n";

    return 0;
}
