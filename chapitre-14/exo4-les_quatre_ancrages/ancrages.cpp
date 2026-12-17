// Chapitre 14 - Exercice 4 : les quatre ancrages
// Pour chaque image, la position d'un panneau ancre au monde, au corps, a la
// main et a la tete, vue de dessus, et s'il est dans la vue de la tete.

#include <cstdio>
#include <iostream>

struct Vec {
    long long x;
    long long z;
};

// Lacet ramene entre 0 et 3 par le reste positif de la division par 4.
long long Quart(long long k) {
    return ((k % 4) + 4) % 4;
}

// Decalage local (a, b) tourne de k quarts de tour.
Vec Tourner(Vec v, long long k) {
    switch (Quart(k)) {
    case 1:
        return {v.z, -v.x};
    case 2:
        return {-v.x, -v.z};
    case 3:
        return {-v.z, v.x};
    default:
        return v;
    }
}

// VU si le panneau est devant la tete, dans un cone de 45 degres de chaque cote.
bool EstVu(Vec tete, long long lacet, Vec panneau) {
    static const Vec avants[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    static const Vec droites[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    const long long q = Quart(lacet);
    const Vec v = {panneau.x - tete.x, panneau.z - tete.z};
    const long long f = v.x * avants[q].x + v.z * avants[q].z;
    const long long g = v.x * droites[q].x + v.z * droites[q].z;
    const long long absG = (g < 0) ? -g : g;
    return f > 0 && absG <= f;
}

int main() {
    Vec monde = {0, 0};
    Vec corps = {0, 0};
    Vec localTete = {0, 0};
    Vec localMain = {0, 0};
    long long n = 0;
    std::cin >> monde.x >> monde.z >> corps.x >> corps.z;
    std::cin >> localTete.x >> localTete.z >> localMain.x >> localMain.z;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    const char *noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    long long vus[4] = {0, 0, 0, 0};

    for (long long t = 1; t <= n; ++t) {
        Vec tete = {0, 0};
        Vec main = {0, 0};
        long long hk = 0;
        long long pk = 0;
        if (!(std::cin >> tete.x >> tete.z >> hk >> main.x >> main.z >> pk)) {
            break;
        }

        const Vec dm = Tourner(localMain, pk);
        const Vec dt = Tourner(localTete, hk);
        const Vec places[4] = {
            monde,                                  // fixe dans le lieu
            {tete.x + corps.x, tete.z + corps.z},   // suit la position, pas le lacet
            {main.x + dm.x, main.z + dm.z},         // suit la main et son lacet
            {tete.x + dt.x, tete.z + dt.z},         // suit la tete et son lacet
        };

        for (int i = 0; i < 4; ++i) {
            const bool vu = EstVu(tete, hk, places[i]);
            if (vu) {
                ++vus[i];
            }
            std::printf("%lld %s %lld %lld %s\n", t, noms[i], places[i].x, places[i].z,
                        vu ? "VU" : "HORS");
        }
    }

    std::printf("VU MONDE %lld CORPS %lld MAIN %lld TETE %lld\n", vus[0], vus[1], vus[2], vus[3]);
    return 0;
}
