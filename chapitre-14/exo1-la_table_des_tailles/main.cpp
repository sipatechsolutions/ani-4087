// Chapitre 14 - Exercice 1 : la table des tailles
// Pour chaque lettre, le nombre de pixels de casque qu'elle couvre, son
// verdict de lecture, et la hauteur minimale lisible a sa distance.

#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;

    long long l = 0;  // pixels du casque sur le champ horizontal
    long long c = 0;  // champ horizontal, en degres
    long long n = 0;  // nombre de lettres
    std::cin >> l >> c;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    // Densite en pixels par degre : division reelle, jamais entiere.
    const double densite = static_cast<double>(l) / static_cast<double>(c);

    // Angle qui couvre exactement 20 pixels, en degres puis en radians.
    const double angleMin = 20.0 / densite;
    const double demiAngleMinRad = (angleMin / 2.0) * PI / 180.0;

    long long lisibles = 0;
    for (long long i = 0; i < n; ++i) {
        long long h = 0;
        long long d = 0;
        if (!(std::cin >> h >> d)) {
            break;
        }

        // atan rend des radians : on convertit en degres avant la densite.
        const double angleRad = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d));
        const double angleDeg = angleRad * 180.0 / PI;
        const double p = angleDeg * densite;

        // Le verdict se juge sur p non arrondi.
        const char *verdict = "LISIBLE";
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        // Hauteur minimale, arrondie vers le haut.
        const double m = 2.0 * d * std::tan(demiAngleMinRad);
        const long long mEntier = static_cast<long long>(std::ceil(m));

        std::printf("%lld %lld %.1f %s %lld\n", h, d, p, verdict, mEntier);
    }

    std::printf("LISIBLES %lld SUR %lld\n", lisibles, n);
    return 0;
}
