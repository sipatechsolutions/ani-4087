// Chapitre 14 - Exercice 8 : le decalage oublie
// Le visiteur se deplace au manche : on ajoute un decalage au monde. On compare
// un auditeur qui recoit ce decalage (AVEC) a un auditeur qui l'oublie (SANS).

#include <cstdio>
#include <iostream>

struct Vec {
    long long x;
    long long z;
};

// Racine carree entiere, arrondie vers le bas, sans passer par les doubles.
long long RacineEntiere(long long n) {
    if (n <= 0) {
        return 0;
    }
    long long r = 0;
    long long pas = 1;
    while (pas * pas <= n) {
        pas *= 2;
    }
    // Recherche dichotomique de la plus grande valeur dont le carre tient dans n.
    for (; pas > 0; pas /= 2) {
        if ((r + pas) * (r + pas) <= n) {
            r += pas;
        }
    }
    return r;
}

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

// Distance et cote de la source, pour un auditeur et un lacet donnes.
void Entendre(Vec auditeur, long long k, Vec source, long long &dist, const char *&cote) {
    static const Vec droites[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    const long long q = ((k % 4) + 4) % 4;
    const Vec v = {source.x - auditeur.x, source.z - auditeur.z};
    dist = RacineEntiere(v.x * v.x + v.z * v.z);
    const long long r = v.x * droites[q].x + v.z * droites[q].z;
    if (r > 0) {
        cote = "DROITE";
    } else if (r < 0) {
        cote = "GAUCHE";
    } else {
        cote = "AXE";
    }
}

int main() {
    Vec source = {0, 0};
    long long n = 0;
    std::cin >> source.x >> source.z;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    Vec decalage = {0, 0};
    long long ecartMax = 0;

    for (long long t = 1; t <= n; ++t) {
        Vec tete = {0, 0};
        long long k = 0;
        Vec manche = {0, 0};
        if (!(std::cin >> tete.x >> tete.z >> k >> manche.x >> manche.z)) {
            break;
        }

        // Le deplacement du manche s'ajoute au decalage avant tout autre calcul.
        decalage.x += manche.x;
        decalage.z += manche.z;

        const Vec avec = {tete.x + decalage.x, tete.z + decalage.z};
        const Vec sans = tete;  // l'oubli : la tete seule, sans le decalage

        long long distAvec = 0;
        long long distSans = 0;
        const char *coteAvec = "AXE";
        const char *coteSans = "AXE";
        Entendre(avec, k, source, distAvec, coteAvec);
        Entendre(sans, k, source, distSans, coteSans);

        const long long ecart = Absolu(distAvec - distSans);
        if (ecart > ecartMax) {
            ecartMax = ecart;
        }

        std::printf("%lld AVEC %lld %s SANS %lld %s\n", t, distAvec, coteAvec, distSans, coteSans);
    }

    std::printf("ECART_MAX %lld\n", ecartMax);
    return 0;
}
