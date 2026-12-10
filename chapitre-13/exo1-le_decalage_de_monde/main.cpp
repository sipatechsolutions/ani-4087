// Chapitre 13 - Exercice 1 : le decalage de monde
// Deplace l'utilisateur au manche, image par image, sans jamais ecrire dans
// la pose de sa tete : on accumule un decalage de monde (x, z).

#include <cmath>
#include <iostream>
#include <string>

int main() {
    const double PI = 3.14159265358979323846;

    long long v = 0;   // vitesse maximale, en mm par seconde
    long long dz = 0;  // zone morte du manche, en milliemes
    long long n = 0;   // nombre d'images
    std::cin >> v >> dz;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    // Le decalage reste en double : l'arrondir a chaque image le ferait deriver.
    double x = 0.0;
    double z = 0.0;
    double distance = 0.0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long sx = 0;
        long long sy = 0;
        long long dt = 0;
        if (!(std::cin >> lacet >> tangage >> sx >> sy >> dt)) {
            break;
        }

        std::string etat = "MARCHE";

        if (sx * sx + sy * sy < dz * dz) {
            // Zone morte : on compare les carres, en entiers, sans racine.
            etat = "ZONE_MORTE";
        } else {
            // L'avant du regard, sans sa composante verticale : l'aplatissement.
            const double lr = lacet * PI / 180.0;
            const double tr = tangage * PI / 180.0;
            double fx = -std::sin(lr) * std::cos(tr);
            double fz = -std::cos(lr) * std::cos(tr);
            const double longueur = std::sqrt(fx * fx + fz * fz);

            if (longueur <= 0.0001) {
                // Garde-fou : regard vertical, on ne divise pas par presque zero.
                etat = "VERTICAL";
            } else {
                // Renormalisation, puis la droite calculee dans le plan du sol.
                fx = fx / longueur;
                fz = fz / longueur;
                const double rx = -fz;
                const double rz = fx;

                // Zone morte retiree puis remise a l'echelle : la vitesse repart de zero.
                const double a = std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
                const double m = dz / 1000.0;
                const double u = (a - m) / (1.0 - m);
                const double d = v * u * dt / 1000.0;

                // Direction du manche, puis le pas dans le repere du sol.
                const double nx = sx / (1000.0 * a);
                const double ny = sy / (1000.0 * a);
                const double px = (fx * ny + rx * nx) * d;
                const double pz = (fz * ny + rz * nx) * d;

                x += px;
                z += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }

        // On n'arrondit qu'a l'affichage.
        std::cout << i << " " << std::llround(x) << " " << std::llround(z) << " " << etat << "\n";
    }

    std::cout << "DISTANCE " << std::llround(distance) << "\n";
    return 0;
}
