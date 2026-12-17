// Chapitre 14 - Exercice 10 : le mur qui etouffe
// Vu de dessus, on compte les rayons qu'un mur coupe entre l'auditeur et la
// source : un rayon donne un saut, trois rayons donnent quatre paliers.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Point {
    long long x;
    long long z;
};

struct Segment {
    Point a;
    Point b;
};

// Signe du produit vectoriel (b - a) x (c - a) : de quel cote de ab est c.
int Orientation(Point a, Point b, Point c) {
    const long long v = (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
    return (v > 0) - (v < 0);
}

// c, aligne avec ab, est-il dans la boite de ab ?
bool SurSegment(Point a, Point b, Point c) {
    return std::min(a.x, b.x) <= c.x && c.x <= std::max(a.x, b.x) && std::min(a.z, b.z) <= c.z &&
           c.z <= std::max(a.z, b.z);
}

// Vrai si les deux segments se coupent ou se touchent, meme par un bout.
bool SeTouchent(Segment s, Segment t) {
    const int o1 = Orientation(s.a, s.b, t.a);
    const int o2 = Orientation(s.a, s.b, t.b);
    const int o3 = Orientation(t.a, t.b, s.a);
    const int o4 = Orientation(t.a, t.b, s.b);
    if (o1 * o2 < 0 && o3 * o4 < 0) {
        return true;
    }
    return (o1 == 0 && SurSegment(s.a, s.b, t.a)) || (o2 == 0 && SurSegment(s.a, s.b, t.b)) ||
           (o3 == 0 && SurSegment(t.a, t.b, s.a)) || (o4 == 0 && SurSegment(t.a, t.b, s.b));
}

bool EstBloque(Segment rayon, const std::vector<Segment> &murs) {
    for (const Segment &mur : murs) {
        if (SeTouchent(rayon, mur)) {
            return true;
        }
    }
    return false;
}

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

int main() {
    long long e = 0;
    Point source = {0, 0};
    long long w = 0;
    std::cin >> e >> source.x >> source.z;
    if (!(std::cin >> w) || w < 0) {
        w = 0;
    }

    std::vector<Segment> murs;
    for (long long i = 0; i < w; ++i) {
        Segment mur = {{0, 0}, {0, 0}};
        if (!(std::cin >> mur.a.x >> mur.a.z >> mur.b.x >> mur.b.z)) {
            break;
        }
        murs.push_back(mur);
    }

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    // Les trois cibles : la source, puis decalee de e en x, puis de e en z.
    const Point cibles[3] = {source, {source.x + e, source.z}, {source.x, source.z + e}};

    long long sautUn = 0;
    long long sautTrois = 0;
    long long precedentUn = 0;
    long long precedentTrois = 0;

    for (long long i = 1; i <= n; ++i) {
        Point auditeur = {0, 0};
        if (!(std::cin >> auditeur.x >> auditeur.z)) {
            break;
        }

        long long b3 = 0;
        long long b1 = 0;
        for (int r = 0; r < 3; ++r) {
            if (EstBloque({auditeur, cibles[r]}, murs)) {
                ++b3;
                if (r == 0) {
                    b1 = 1;  // le rayon seul est le premier
                }
            }
        }

        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;
        const long long v3 = 1000 - std::llround(700.0 * b3 / 3.0);
        const long long c3 = 1000 - 300 * b3;

        // Plus grand saut de volume entre deux positions consecutives.
        if (i > 1) {
            sautUn = std::max(sautUn, Absolu(v1 - precedentUn));
            sautTrois = std::max(sautTrois, Absolu(v3 - precedentTrois));
        }
        precedentUn = v1;
        precedentTrois = v3;

        std::printf("%lld UN %lld %lld %lld TROIS %lld %lld %lld\n", i, b1, v1, c1, b3, v3, c3);
    }

    std::printf("SAUT_MAX UN %lld TROIS %lld\n", sautUn, sautTrois);
    return 0;
}
