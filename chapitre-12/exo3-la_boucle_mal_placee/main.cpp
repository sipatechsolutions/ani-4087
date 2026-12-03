// Chapitre 12 - Exercice 3 : la boucle mal placee
// Calcule ou arrive un objet anime selon la place de la mise a jour
// (dehors ou dedans la boucle des yeux) et juge chaque boucle.

#include <iostream>
#include <string>

int main() {
    long long v = 0;   // vitesse, en millimetres par seconde
    long long dt = 0;  // pas de temps d'une image, en millisecondes
    long long t = 0;   // nombre d'images
    std::cin >> v >> dt >> t;

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    // mm/s x ms = micrometres.
    const long long attendue = t * v * dt;
    std::cout << "ATTENDUE " << attendue << "\n";

    long long fausses = 0;
    for (long long i = 1; i <= n; ++i) {
        long long yeux = 1;
        std::string place;
        long long k = 1;
        if (!(std::cin >> yeux >> place >> k)) {
            break;
        }

        // Dans la boucle des yeux, la mise a jour tourne une fois par oeil.
        const long long u = (place == "DEDANS") ? yeux : 1;

        // Division faite a la fin, sur le produit entier, tronquee vers zero.
        const __int128 produit = static_cast<__int128>(t) * u * v * dt;
        const long long position = static_cast<long long>(produit / k);

        // Le verdict juge la boucle, pas ce que l'on voit.
        std::string verdict = "JUSTE";
        if (u > k) {
            verdict = "TROP_VITE";
        } else if (u < k) {
            verdict = "TROP_LENT";
        }
        if (verdict != "JUSTE") {
            ++fausses;
        }

        std::cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << "\n";
    }

    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}
