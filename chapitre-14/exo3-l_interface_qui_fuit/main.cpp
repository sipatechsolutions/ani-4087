// Chapitre 14 - Exercice 3 : l'interface qui fuit
// Le meme visiteur essaie de regarder un compteur ancre au monde (M) puis
// ancre a la tete (T). Ancre a la tete, l'ecart ne diminue jamais.

#include <cstdio>
#include <iostream>

// Pas de rotation tire de l'ecart vu : moitie tronquee vers zero,
// au moins 1 (avec le signe de l'ecart) tant que l'ecart n'est pas nul.
long long Pas(long long ecart) {
    long long pas = ecart / 2;  // en C++, la division entiere tronque vers zero
    if (pas == 0 && ecart != 0) {
        pas = (ecart > 0) ? 1 : -1;
    }
    return pas;
}

long long Absolu(long long v) {
    return (v < 0) ? -v : v;
}

int main() {
    long long a = 0;  // ecart de depart du compteur, en degres
    long long t = 0;  // tolerance de lecture, en degres
    long long k = 0;  // nombre d'essais
    std::cin >> a >> t >> k;
    if (k < 0) {
        k = 0;
    }

    long long lacetM = 0;
    long long lacetT = 0;
    long long ecartM = a;
    const long long ecartT = a;  // ancre a la tete : toujours A
    long long luM = -1;
    long long luT = -1;

    for (long long essai = 0; essai <= k; ++essai) {
        if (essai > 0) {
            // Chaque simulation tourne d'un pas tire de l'ecart qu'elle voit.
            lacetM += Pas(ecartM);
            ecartM = a - lacetM;
            lacetT += Pas(ecartT);
        }

        // La lecture compte au premier essai qui passe, essai 0 compris.
        if (luM < 0 && Absolu(ecartM) <= t) {
            luM = essai;
        }
        if (luT < 0 && Absolu(ecartT) <= t) {
            luT = essai;
        }

        std::printf("%lld %lld %lld %lld %lld\n", essai, lacetM, ecartM, lacetT, ecartT);
    }

    if (luM >= 0) {
        std::printf("MONDE LU %lld\n", luM);
    } else {
        std::printf("MONDE JAMAIS\n");
    }
    if (luT >= 0) {
        std::printf("TETE LU %lld\n", luT);
    } else {
        std::printf("TETE JAMAIS\n");
    }
    return 0;
}
