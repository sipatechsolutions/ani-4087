// Chapitre 13 - Exercice 6 : la rotation par crans
// Change un axe de manche en rotations par crans, avec un armement qui
// empeche de repeter le cran tant que le manche n'a pas ete relache.

#include <iostream>

int main() {
    long long s = 0;  // seuil, en milliemes
    long long c = 0;  // angle d'un cran, en degres
    std::cin >> s >> c;

    long long n = 0;  // nombre d'images
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;  // au depart, le manche n'est pas arme
    long long cumul = 0;
    long long crans = 0;
    long long sansArmement = 0;

    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        if (!(std::cin >> a)) {
            break;
        }
        const long long absolu = a < 0 ? -a : a;

        long long pivot = 0;
        if (!arme && absolu > s) {
            // Franchissement du seuil : un cran, et le manche s'arme.
            pivot = a > 0 ? c : -c;
            arme = true;
        } else if (arme && 2 * absolu < s) {
            // Il faut relacher sous la moitie du seuil pour recommencer.
            arme = false;
        }

        // Sans armement, chaque image au-dela du seuil aurait donne un cran.
        if (absolu > s) {
            ++sansArmement;
        }
        if (pivot != 0) {
            ++crans;
        }

        cumul += pivot;
        // En C++, % d'un nombre negatif est negatif : on ajoute 360 avant.
        const long long lacet = ((cumul % 360) + 360) % 360;
        std::cout << i << " " << pivot << " " << lacet << "\n";
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << "\n";
    return 0;
}
