// Chapitre 14 - Exercice 6 : l'auditeur qui suit
// La source reste immobile ; seule la tete tourne. A chaque lacet, on calcule
// le gain de chaque oreille et le cote d'ou le son semble venir.

#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>

int main() {
    const double PI = 3.14159265358979323846;

    long long hx = 0;
    long long hy = 0;
    long long hz = 0;
    long long sx = 0;
    long long sy = 0;
    long long sz = 0;
    std::string mode;
    long long n = 0;
    std::cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    // Vecteur de la tete a la source, des centimetres aux metres.
    const double vx = (sx - hx) / 100.0;
    const double vy = (sy - hy) / 100.0;
    const double vz = (sz - hz) / 100.0;
    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool memePlace = (sx == hx && sy == hy && sz == hz);

    // Plancher d'un metre : on n'amplifie jamais au-dela de 1.
    const double att = (dist > 1.0) ? 1.0 / dist : 1.0;

    const bool figee = (mode == "FIGEE");
    long long premierLacet = 0;
    std::set<std::pair<long long, long long>> couples;

    for (long long i = 0; i < n; ++i) {
        long long lacetLu = 0;
        if (!(std::cin >> lacetLu)) {
            break;
        }
        if (i == 0) {
            premierLacet = lacetLu;
        }

        // FIGEE : l'application oublie l'orientation et garde le premier lacet.
        const long long lacet = figee ? premierLacet : lacetLu;
        const double l = lacet * PI / 180.0;

        double g = 1.0;
        double d = 1.0;
        if (!memePlace) {
            // Projection sur la droite de la tete (cos L, 0, -sin L) ;
            // la hauteur compte dans dist, pas au numerateur.
            const double c = (vx * std::cos(l) - vz * std::sin(l)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        const char *cote = "INCERTAIN";
        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        }

        // Gains arrondis au millieme, en entiers : on compte les couples sur ces valeurs.
        const long long gm = std::llround(g * 1000.0);
        const long long dm = std::llround(d * 1000.0);
        couples.insert(std::make_pair(gm, dm));

        std::printf("%lld %lld.%03lld %lld.%03lld %s\n", lacetLu, gm / 1000, gm % 1000, dm / 1000,
                    dm % 1000, cote);
    }

    std::printf("DIFFERENTES %lld\n", static_cast<long long>(couples.size()));
    return 0;
}
