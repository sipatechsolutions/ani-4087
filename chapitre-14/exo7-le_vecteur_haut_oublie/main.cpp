// Chapitre 14 - Exercice 7 : le vecteur haut, oublie
// La droite d'un auditeur se deduit de son avant et de son haut. Sans haut,
// il n'y a pas de droite ; avec un haut faux, les cotes s'inversent.

#include <cstdio>
#include <iostream>

struct Vec3 {
    long long x;
    long long y;
    long long z;
};

long long Scalaire(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produit vectoriel a x b, dans cet ordre : avant puis haut donne la droite.
Vec3 Vectoriel(Vec3 a, Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

bool EstNul(Vec3 v) {
    return v.x == 0 && v.y == 0 && v.z == 0;
}

// Choisit l'un des trois mots selon le signe de la valeur.
const char *ParSigne(long long v, const char *positif, const char *negatif, const char *nul) {
    if (v > 0) {
        return positif;
    }
    if (v < 0) {
        return negatif;
    }
    return nul;
}

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    long long incomplets = 0;
    for (long long i = 1; i <= n; ++i) {
        Vec3 f = {0, 0, 0};
        Vec3 u = {0, 0, 0};
        Vec3 s = {0, 0, 0};
        if (!(std::cin >> f.x >> f.y >> f.z >> u.x >> u.y >> u.z >> s.x >> s.y >> s.z)) {
            break;
        }

        const Vec3 r = Vectoriel(f, u);

        // La droite nulle se teste avant de chercher un cote.
        const char *cote = "SANS_DROITE";
        if (!EstNul(r)) {
            cote = ParSigne(Scalaire(s, r), "DROITE", "GAUCHE", "MILIEU");
        }

        const char *haut = "INCONNU";
        if (!EstNul(u)) {
            haut = ParSigne(Scalaire(s, u), "DESSUS", "DESSOUS", "NIVEAU");
        }

        const char *avant = ParSigne(Scalaire(s, f), "DEVANT", "DERRIERE", "TRAVERS");

        if (EstNul(r) || EstNul(u)) {
            ++incomplets;
        }

        std::printf("%lld %s %s %s\n", i, cote, haut, avant);
    }

    std::printf("INCOMPLETS %lld SUR %lld\n", incomplets, n);
    return 0;
}
