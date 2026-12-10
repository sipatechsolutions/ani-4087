// Chapitre 13 - Exercice 2 : les quatre fautes
// Mesure, pour plusieurs poses de la tete, les defauts d'un deplacement naif
// qui prend l'avant et la droite de la tete telles quelles.

#include <cmath>
#include <iostream>
#include <string>

int main() {
    const double PI = 3.14159265358979323846;

    long long v = 0;  // vitesse, en mm par seconde
    long long n = 0;  // nombre de poses
    std::cin >> v;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    long long plonge = 0;
    long long monte = 0;
    long long lent = 0;
    long long roule = 0;
    long long garde = 0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long roulis = 0;
        if (!(std::cin >> lacet >> tangage >> roulis)) {
            break;
        }

        const double l = lacet * PI / 180.0;
        const double t = tangage * PI / 180.0;
        const double r = roulis * PI / 180.0;

        // L'avant de la tete et la composante verticale de sa droite, tels quels.
        const double fx = -std::cos(t) * std::sin(l);
        const double fy = std::sin(t);
        const double fz = -std::cos(t) * std::cos(l);
        const double ry = std::sin(r) * std::cos(t);
        const double horizontal = std::sqrt(fx * fx + fz * fz);

        // On arrondit d'abord, on compare ensuite.
        const long long vy = std::llround(v * fy);
        const long long h = std::llround(v * horizontal);
        const long long ly = std::llround(v * ry);

        std::string symptomes;
        if (vy < 0) {
            symptomes += " PLONGE";
            ++plonge;
        }
        if (vy > 0) {
            symptomes += " MONTE";
            ++monte;
        }
        if (h < v) {
            symptomes += " LENT";
            ++lent;
        }
        if (ly != 0) {
            symptomes += " ROULE";
            ++roule;
        }
        // Le garde-fou se teste sur la valeur exacte, avant tout arrondi.
        if (horizontal <= 0.0001) {
            symptomes += " GARDE";
            ++garde;
        }
        if (symptomes.empty()) {
            symptomes = " AUCUNE";
        }

        std::cout << i << " " << vy << " " << h << " " << ly << symptomes << "\n";
    }

    std::cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent
              << " ROULE " << roule << " GARDE " << garde << "\n";
    return 0;
}
