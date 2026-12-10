// Chapitre 13 - Exercice 5 : la teleportation
// Vise un point au sol avec un rayon, et y fait sauter l'utilisateur au
// relachement de la gachette : jamais pendant la visee, jamais hors de la salle.

#include <iostream>

int main() {
    long long l = 0;  // la salle va de -L a L, en x comme en z
    std::cin >> l;

    long long px = 0;  // position de l'utilisateur au sol
    long long pz = 0;
    std::cin >> px >> pz;

    long long n = 0;  // nombre d'images
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    bool tenue = false;       // avant la premiere image, la gachette est lachee
    bool viseValide = false;  // ce qu'on visait a la derniere image tenue
    long long viseX = 0;
    long long viseZ = 0;
    long long sauts = 0;

    for (long long i = 1; i <= n; ++i) {
        long long g = 0;
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        if (!(std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz)) {
            break;
        }

        if (g != 0) {
            // On vise. Un rayon qui ne descend pas ne touche jamais le sol.
            tenue = true;
            viseValide = false;
            if (dy < 0) {
                // La division se fait a la fin, tronquee vers zero comme en C++.
                viseX = ox + dx * oy / (-dy);
                viseZ = oz + dz * oy / (-dy);
                // Un point pose sur le bord de la salle reste valide.
                viseValide = -l <= viseX && viseX <= l && -l <= viseZ && viseZ <= l;
            }

            if (viseValide) {
                std::cout << i << " VISE " << viseX << " " << viseZ << "\n";
            } else {
                std::cout << i << " VISE HORS\n";
            }
        } else if (tenue) {
            // Relachement : seul compte le point vise a la derniere image tenue.
            // L'orientation ne change jamais pendant le saut.
            tenue = false;
            if (viseValide) {
                px = viseX;
                pz = viseZ;
                ++sauts;
                std::cout << i << " SAUT " << px << " " << pz << "\n";
            } else {
                std::cout << i << " ANNULE\n";
            }
        }
    }

    std::cout << "POSITION " << px << " " << pz << "\n";
    std::cout << "SAUTS " << sauts << "\n";
    return 0;
}
