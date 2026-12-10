// Chapitre 13 - Exercice 7 : le vignettage
// Ferme et rouvre un vignettage peu a peu, image par image, selon la vitesse
// de l'utilisateur : il ne saute jamais d'un coup a sa cible.

#include <iostream>

int main() {
    long long vmax = 0;  // vitesse de pleine fermeture, en mm par seconde
    long long f = 0;     // fermeture maximale, en milliemes du champ masque
    long long pf = 0;    // ce que la fermeture peut gagner en une image
    long long po = 0;    // ce qu'elle peut perdre en une image
    long long hz = 0;    // images par seconde
    long long n = 0;     // nombre d'images
    std::cin >> vmax >> f >> pf >> po >> hz;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    long long c = 0;  // la fermeture vaut 0 au depart
    long long maximum = 0;
    long long assombries = 0;

    for (long long i = 1; i <= n; ++i) {
        long long vitesse = 0;
        if (!(std::cin >> vitesse)) {
            break;
        }

        // Au-dela de vmax, la cible reste a la fermeture maximale.
        if (vitesse > vmax) {
            vitesse = vmax;
        }
        const long long cible = f * vitesse / vmax;

        // On avance vers la cible a pas limites, sans jamais la depasser.
        if (cible > c) {
            c = c + pf < cible ? c + pf : cible;
        } else if (cible < c) {
            c = c - po > cible ? c - po : cible;
        }

        if (c > maximum) {
            maximum = c;
        }
        if (c > 0) {
            ++assombries;
        }

        std::cout << i << " " << cible << " " << c << "\n";
    }

    // Nombre d'images pour aller de 0 a F, arrondi a l'entier superieur.
    const long long imagesFermeture = (f + pf - 1) / pf;
    const long long imagesOuverture = (f + po - 1) / po;

    std::cout << "FERMETURE " << imagesFermeture << " IMAGES " << imagesFermeture * 1000 / hz
              << " MS\n";
    std::cout << "OUVERTURE " << imagesOuverture << " IMAGES " << imagesOuverture * 1000 / hz
              << " MS\n";
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << assombries << "\n";
    return 0;
}
