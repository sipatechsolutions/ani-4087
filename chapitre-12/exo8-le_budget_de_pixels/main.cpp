// Chapitre 12 - Exercice 8 : le budget de pixels
// Calcule le debit de pixels de plusieurs affichages et le compare a celui
// du premier.

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct Configuration {
    std::string nom;
    long long debit;
};

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::vector<Configuration> configs;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long w = 0;
        long long h = 0;
        long long y = 0;
        long long f = 0;
        if (!(std::cin >> nom >> w >> h >> y >> f)) {
            break;
        }
        // Pixels a remplir chaque seconde : une image par oeil, f fois par seconde.
        configs.push_back(Configuration{nom, w * h * y * f});
    }

    if (configs.empty()) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    for (const Configuration& c : configs) {
        std::cout << c.nom << " DEBIT " << c.debit << "\n";
    }

    // Rapport au premier affichage, en pour cent, tronque.
    const long long reference = configs.front().debit;
    for (const Configuration& c : configs) {
        std::cout << "RAPPORT " << c.nom << " ";
        if (reference == 0) {
            std::cout << "AUCUN\n";
        } else {
            std::cout << (c.debit * 100 / reference) << "\n";
        }
    }

    // Le plus gros debit ; a egalite, le premier.
    std::size_t plusGourmand = 0;
    for (std::size_t i = 1; i < configs.size(); ++i) {
        if (configs[i].debit > configs[plusGourmand].debit) {
            plusGourmand = i;
        }
    }
    std::cout << "PLUS_GOURMAND " << configs[plusGourmand].nom << "\n";

    return 0;
}
