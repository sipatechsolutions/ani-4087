// Chapitre 13 - Exercice 3 : le decalage applique a moitie
// Compare ce que voit l'utilisateur quand le decalage de monde s'applique a
// tout ce qui est suivi (JUSTE), puis a la camera seule (MOITIE).

#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;  // nombre de pas
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    // Le decalage est la somme des pas ; il ne touche jamais la hauteur.
    long long ox = 0;
    long long oz = 0;
    for (long long i = 0; i < n; ++i) {
        long long dx = 0;
        long long dz = 0;
        if (!(std::cin >> dx >> dz)) {
            break;
        }
        ox += dx;
        oz += dz;
    }

    long long tx = 0;
    long long ty = 0;
    long long tz = 0;
    std::cin >> tx >> ty >> tz;

    long long m = 0;  // nombre d'objets
    if (!(std::cin >> m) || m < 0) {
        m = 0;
    }

    std::cout << "DECALAGE " << ox << " " << oz << "\n";
    if (m == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    // La camera est decalee dans les deux versions.
    const long long cx = tx + ox;
    const long long cy = ty;
    const long long cz = tz + oz;

    std::vector<std::string> decroches;

    for (long long i = 0; i < m; ++i) {
        std::string nom;
        std::string type;
        long long x = 0;
        long long y = 0;
        long long z = 0;
        if (!(std::cin >> nom >> type >> x >> y >> z)) {
            break;
        }

        // Position dans le monde. Le decor (D) ne recoit jamais le decalage.
        long long jx = x;
        long long jz = z;
        if (type == "S") {
            // Ce qui est suivi suit le joueur... sauf dans la version a moitie.
            jx = x + ox;
            jz = z + oz;
        }

        // Ce que voit l'utilisateur : la position de l'objet moins celle de la camera.
        const long long vjx = jx - cx;
        const long long vjy = y - cy;
        const long long vjz = jz - cz;
        const long long vmx = x - cx;
        const long long vmy = y - cy;
        const long long vmz = z - cz;

        std::cout << nom << " JUSTE " << vjx << " " << vjy << " " << vjz
                  << " MOITIE " << vmx << " " << vmy << " " << vmz << "\n";

        if (vjx != vmx || vjy != vmy || vjz != vmz) {
            decroches.push_back(nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& nom : decroches) {
        std::cout << " " << nom;
    }
    std::cout << "\n";
    return 0;
}
