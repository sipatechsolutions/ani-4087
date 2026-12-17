// Chapitre 14 - Exercice 2 : le panneau ancre au monde
// Le panneau reste fixe ; on suit le visiteur et on dit, pour chaque
// position, s'il voit la face, s'il est trop pres, et s'il peut lire.

#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;

    long long l = 0;
    long long c = 0;
    long long px = 0;
    long long pz = 0;
    long long nx = 0;
    long long nz = 0;
    long long h = 0;
    long long nombre = 0;
    std::cin >> l >> c >> px >> pz >> nx >> nz >> h;
    if (!(std::cin >> nombre) || nombre < 0) {
        nombre = 0;
    }

    const double densite = static_cast<double>(l) / static_cast<double>(c);

    long long lisibles = 0;
    bool retenue = false;      // au moins une position ni DOS ni TROP_PRES
    double distanceMax = 0.0;  // plus grande distance retenue

    for (long long i = 1; i <= nombre; ++i) {
        long long x = 0;
        long long z = 0;
        if (!(std::cin >> x >> z)) {
            break;
        }

        const long long vx = x - px;
        const long long vz = z - pz;

        // Produit scalaire avec la normale : nul ou negatif, on voit le dos.
        if (vx * nx + vz * nz <= 0) {
            std::printf("%lld DOS\n", i);
            continue;
        }

        // Limite de 500 mm comparee sur les carres, en entiers.
        const long long carre = vx * vx + vz * vz;
        const double d = std::sqrt(static_cast<double>(carre));
        if (carre < 250000) {
            std::printf("%lld %lld TROP_PRES\n", i, static_cast<long long>(std::llround(d)));
            continue;
        }

        const double angleDeg = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d)) * 180.0 / PI;
        const double p = angleDeg * densite;

        const char *verdict = "LISIBLE";
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        // Lisible ou non, la position compte pour la hauteur minimale.
        if (!retenue || d > distanceMax) {
            distanceMax = d;
        }
        retenue = true;

        std::printf("%lld %lld %.1f %s\n", i, static_cast<long long>(std::llround(d)), p, verdict);
    }

    std::printf("LISIBLE %lld SUR %lld\n", lisibles, nombre);
    if (retenue) {
        const double demiAngleRad = (20.0 / densite / 2.0) * PI / 180.0;
        const double m = 2.0 * distanceMax * std::tan(demiAngleRad);
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(m)));
    } else {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    }
    return 0;
}
