// Chapitre 13 - Exercice 9 : le premier essai
// Relit le journal d'un essai de confort : decoupe les segments de mouvement,
// donne a chacun son risque, trouve le moment ou il fallait arreter et mesure
// le conflit accumule avant ce moment.

#include <iostream>
#include <string>
#include <vector>

namespace {

struct Segment {
    long long debut;
    long long fin;
    std::string genre;
};

std::string risque(const std::string& genre) {
    if (genre == "TETE" || genre == "MARCHE") {
        return "NUL";  // les deux sens s'accordent
    }
    if (genre == "CONSTANTE") {
        return "FAIBLE";  // pas d'acceleration a ressentir
    }
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return "FORT";
    }
    if (genre == "ROTATION" || genre == "SUBI") {
        return "TRES_FORT";
    }
    return "INCONNU";
}

}  // namespace

int main() {
    long long duree = 0;  // T, en secondes
    long long n = 0;      // nombre d'evenements du journal
    std::cin >> duree;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::vector<Segment> segments;
    bool signeVu = false;
    long long instantSigne = 0;
    std::string genreSigne;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        std::string type;
        std::string genre;
        if (!(std::cin >> t >> type >> genre)) {
            break;
        }

        if (type == "MOUVEMENT") {
            // Un mouvement ferme le segment en cours et en ouvre un, jusqu'a T par defaut.
            if (!segments.empty()) {
                segments.back().fin = t;
            }
            segments.push_back({t, duree, genre});
        } else if (type == "SIGNE" && !signeVu) {
            // Seul le premier signe decide de l'arret.
            signeVu = true;
            instantSigne = t;
            genreSigne = genre;
        }
    }

    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    }
    for (const Segment& segment : segments) {
        std::cout << "SEGMENT " << segment.debut << " " << segment.fin << " " << segment.genre
                  << " " << risque(segment.genre) << "\n";
    }

    if (signeVu) {
        std::cout << "PREMIER_SIGNE " << instantSigne << " " << genreSigne << "\n";
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }

    // On arrete au premier signe, ou a la fin de l'essai s'il n'y en a aucun.
    const long long arret = signeVu ? instantSigne : duree;

    // Le conflit : les secondes passees en risque FORT ou TRES_FORT avant l'arret.
    long long conflit = 0;
    for (const Segment& segment : segments) {
        const std::string niveau = risque(segment.genre);
        if (niveau != "FORT" && niveau != "TRES_FORT") {
            continue;
        }
        const long long fin = segment.fin < arret ? segment.fin : arret;
        if (fin > segment.debut) {
            conflit += fin - segment.debut;
        }
    }

    std::cout << "ARRET " << arret << "\n";
    std::cout << "CONFLIT " << conflit << "\n";
    std::cout << "DE_TROP " << duree - arret << "\n";
    return 0;
}
