// Chapitre 13 - Exercice 10 : trois configurations, trois personnes
// Classe des configurations de deplacement selon les notes de plusieurs
// personnes, compare les classements et lit l'effet de l'ordre des essais.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Le nom place au rang voulu chez tout le monde, ou AUCUNE.
std::string partout(const std::vector<std::vector<std::string>>& classements, std::size_t rang) {
    if (classements.empty() || classements[0].size() <= rang) {
        return "AUCUNE";
    }
    const std::string& candidat = classements[0][rang];
    for (const std::vector<std::string>& classement : classements) {
        if (classement.size() <= rang || classement[rang] != candidat) {
            return "AUCUNE";
        }
    }
    return candidat;
}

}  // namespace

int main() {
    long long p = 0;  // nombre de personnes
    long long c = 0;  // nombre de configurations
    std::cin >> p >> c;
    if (p < 0) {
        p = 0;
    }
    if (c < 0) {
        c = 0;
    }
    const std::size_t nbConfigs = static_cast<std::size_t>(c);

    std::vector<std::string> noms(nbConfigs);
    for (std::string& nom : noms) {
        std::cin >> nom;
    }

    if (p == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::vector<long long> sommeParConfig(nbConfigs, 0);
    std::vector<long long> sommeParRang(nbConfigs, 0);
    std::vector<std::vector<std::string>> classements;

    for (long long i = 0; i < p; ++i) {
        std::string personne;
        if (!(std::cin >> personne)) {
            break;
        }

        // Les notes rangees dans l'ordre de la ligne des noms.
        std::vector<long long> notes(nbConfigs, 0);
        for (std::size_t rang = 0; rang < nbConfigs; ++rang) {
            std::string config;
            long long note = 0;
            std::cin >> config >> note;
            sommeParRang[rang] += note;  // le rang de passage, dans l'ordre des essais
            for (std::size_t j = 0; j < nbConfigs; ++j) {
                if (noms[j] == config) {
                    notes[j] = note;
                    sommeParConfig[j] += note;
                }
            }
        }

        // De la mieux notee a la moins bien notee ; stable_sort garde l'ordre
        // de la ligne des noms a note egale.
        std::vector<std::size_t> ordre(nbConfigs);
        for (std::size_t j = 0; j < nbConfigs; ++j) {
            ordre[j] = j;
        }
        std::stable_sort(ordre.begin(), ordre.end(), [&notes](std::size_t a, std::size_t b) {
            return notes[a] > notes[b];
        });

        std::vector<std::string> classement;
        std::cout << personne;
        for (std::size_t j : ordre) {
            std::cout << " " << noms[j];
            classement.push_back(noms[j]);
        }
        std::cout << "\n";
        classements.push_back(classement);
    }

    bool identiques = true;
    for (const std::vector<std::string>& classement : classements) {
        if (classement != classements[0]) {
            identiques = false;
        }
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << "\n";

    // Les moyennes sont en dixiemes : somme fois 10, divisee par P, tronquee.
    for (std::size_t j = 0; j < nbConfigs; ++j) {
        std::cout << "MOYENNE " << noms[j] << " " << sommeParConfig[j] * 10 / p << "\n";
    }
    for (std::size_t rang = 0; rang < nbConfigs; ++rang) {
        std::cout << "PASSAGE " << rang + 1 << " " << sommeParRang[rang] * 10 / p << "\n";
    }

    std::cout << "PREMIER_PARTOUT " << partout(classements, 0) << "\n";
    std::cout << "SECOND_PARTOUT " << partout(classements, 1) << "\n";
    return 0;
}
