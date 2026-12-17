// Chapitre 14 - Exercice 5 : l'interface en surface
// Un rayon parti de la main remplace la souris : on cherche ou il touche le
// panneau pose dans le monde, puis on traduit ce point en pixel de l'image.

#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    long long cx = 0;
    long long cy = 0;
    long long zp = 0;
    long long w = 0;
    long long h = 0;
    long long largeurPx = 0;
    long long hauteurPx = 0;
    long long r = 0;
    std::cin >> cx >> cy >> zp >> w >> h >> largeurPx >> hauteurPx;
    if (!(std::cin >> r) || r < 0) {
        r = 0;
    }

    // Bords du panneau, en nombres a virgule : W / 2 peut ne pas etre entier.
    const double gauche = cx - w / 2.0;
    const double haut = cy + h / 2.0;

    long long touches = 0;
    for (long long i = 1; i <= r; ++i) {
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        if (!(std::cin >> ox >> oy >> oz >> dx >> dy >> dz)) {
            break;
        }

        // Les trois refus, dans l'ordre, avant tout calcul.
        if (oz <= zp) {
            std::printf("%lld DOS\n", i);
            continue;
        }
        if (dz == 0) {
            std::printf("%lld PARALLELE\n", i);
            continue;
        }
        if (dz > 0) {
            std::printf("%lld OPPOSE\n", i);
            continue;
        }

        // Point touche dans le plan z = zp, calcule en double.
        const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
        const double x = ox + t * dx;
        const double y = oy + t * dy;

        // u de gauche a droite ; v du haut vers le bas (y monte, les lignes descendent).
        const double u = (x - gauche) / static_cast<double>(w);
        const double v = (haut - y) / static_cast<double>(h);

        // Bord droit et bord bas exclus.
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::printf("%lld HORS\n", i);
            continue;
        }

        const long long col = static_cast<long long>(std::floor(u * largeurPx));
        const long long lig = static_cast<long long>(std::floor(v * hauteurPx));
        ++touches;
        std::printf("%lld PIXEL %lld %lld\n", i, col, lig);
    }

    std::printf("TOUCHES %lld SUR %lld\n", touches, r);
    return 0;
}
