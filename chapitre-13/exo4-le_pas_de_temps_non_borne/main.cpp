// Chapitre 13 - Exercice 4 : le pas de temps non borne
// Calcule la distance parcourue au manche, sans puis avec une borne sur le
// pas de temps, et repere le plus grand saut d'une seule image.

#include <iostream>

namespace {

struct Bilan {
    long long distance = 0;  // somme des deplacements, en micrometres
    long long saut = 0;      // plus grande valeur absolue d'un deplacement
    long long image = 0;     // premiere image qui atteint ce saut
};

void ajouter(Bilan& bilan, long long deplacement, long long image) {
    bilan.distance += deplacement;
    const long long absolu = deplacement < 0 ? -deplacement : deplacement;
    if (absolu > bilan.saut) {
        bilan.saut = absolu;
        bilan.image = image;
    }
}

void afficher(const char* version, const Bilan& bilan) {
    std::cout << version << " DISTANCE " << bilan.distance << " SAUT " << bilan.saut
              << " IMAGE ";
    if (bilan.saut == 0) {
        std::cout << "AUCUNE";
    } else {
        std::cout << bilan.image;
    }
    std::cout << "\n";
}

}  // namespace

int main() {
    long long v = 0;             // vitesse, en mm par seconde
    long long borne = 0;         // B : le plus grand pas accepte, en ms
    long long remplacement = 0;  // D : le pas qui remplace un pas refuse, en ms
    std::cin >> v >> borne >> remplacement;

    long long t0 = 0;
    long long n = 0;
    std::cin >> t0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    Bilan sansBorne;
    Bilan avecBorne;
    long long remplaces = 0;
    long long precedent = t0;  // le premier pas part de t0, pas de zero

    for (long long i = 1; i <= n; ++i) {
        long long t = 0;
        long long p = 0;
        if (!(std::cin >> t >> p)) {
            break;
        }

        // Une horloge qui recule donne un pas negatif.
        const long long pas = t - precedent;
        precedent = t;

        // Un pas negatif ou plus grand que B est remplace par D, manche pousse ou non.
        long long pasBorne = pas;
        if (pas < 0 || pas > borne) {
            pasBorne = remplacement;
            ++remplaces;
        }

        // mm par seconde fois millisecondes : des micrometres, sur 64 bits.
        ajouter(sansBorne, v * pas * p, i);
        ajouter(avecBorne, v * pasBorne * p, i);
    }

    afficher("SANS_BORNE", sansBorne);
    afficher("AVEC_BORNE", avecBorne);
    std::cout << "REMPLACES " << remplaces << "\n";
    return 0;
}
