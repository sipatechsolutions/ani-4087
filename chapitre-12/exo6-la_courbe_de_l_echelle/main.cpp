// Chapitre 12 - Exercice 6 : la courbe de l'echelle
// Calcule la taille d'image par oeil pour plusieurs echelles, predit le temps
// de la carte graphique et trouve la plus grande echelle qui tient.

#include <iostream>
#include <string>

int main() {
    std::string source;
    long long largeur = 0;
    long long hauteur = 0;
    std::cin >> source >> largeur >> hauteur;

    // Le simulateur recommande une moitie de fenetre par oeil.
    long long w = largeur;
    long long h = hauteur;
    if (source == "SIM") {
        w = largeur / 2;
    }

    long long a = 0;       // cout fixe d'une image
    long long b = 0;       // cout d'un million de pixels par oeil
    long long budget = 0;
    std::cin >> a >> b >> budget;

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::cout << "RECOMMANDE " << w << " " << h << "\n";

    bool trouvee = false;
    long long meilleure = 0;

    for (long long i = 0; i < n; ++i) {
        long long s = 0;
        if (!(std::cin >> s)) {
            break;
        }
        // Echelle bornee entre 20 et 200.
        if (s < 20) {
            s = 20;
        }
        if (s > 200) {
            s = 200;
        }

        // Plancher de 64 pixels.
        long long lw = w * s / 100;
        long long lh = h * s / 100;
        if (lw < 64) {
            lw = 64;
        }
        if (lh < 64) {
            lh = 64;
        }

        const long long p = lw * lh;
        // Division tronquee faite a la fin du calcul.
        const long long gpu =
            a + static_cast<long long>(static_cast<__int128>(b) * p / 1000000);
        const bool ok = gpu <= budget;

        std::cout << s << " " << lw << " " << lh << " " << p << " " << gpu << " "
                  << (ok ? "OK" : "TROP") << "\n";

        // On garde la plus grande echelle qui tient, pas la derniere.
        if (ok && (!trouvee || s > meilleure)) {
            meilleure = s;
            trouvee = true;
        }
    }

    if (trouvee) {
        std::cout << "MEILLEURE " << meilleure << "\n";
    } else {
        std::cout << "MEILLEURE AUCUNE\n";
    }

    return 0;
}
