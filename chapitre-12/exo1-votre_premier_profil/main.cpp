// Chapitre 12 - Exercice 1 : votre premier profil
// Lit les compteurs d'un renderer image par image, affiche la mediane et le
// maximum de chaque compteur, puis dit quel processeur limite le rendu.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    const int NB_COMPTEURS = 5;
    const char* noms[NB_COMPTEURS] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    // Sans aucune image, il n'y a rien a mesurer.
    if (n == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    // Une colonne par compteur : chaque compteur se traite a part.
    std::vector<std::vector<long long>> colonnes(NB_COMPTEURS);
    for (long long image = 0; image < n; ++image) {
        for (int k = 0; k < NB_COMPTEURS; ++k) {
            long long valeur = 0;
            std::cin >> valeur;
            colonnes[k].push_back(valeur);
        }
    }

    long long mediane[NB_COMPTEURS] = {0, 0, 0, 0, 0};
    long long maximum[NB_COMPTEURS] = {0, 0, 0, 0, 0};

    for (int k = 0; k < NB_COMPTEURS; ++k) {
        std::vector<long long>& colonne = colonnes[k];
        if (colonne.empty()) {
            continue;
        }
        // On trie la colonne seule, sans toucher aux autres.
        std::sort(colonne.begin(), colonne.end());
        const std::size_t place = (colonne.size() - 1) / 2;
        mediane[k] = colonne[place];
        maximum[k] = colonne.back();
    }

    for (int k = 0; k < NB_COMPTEURS; ++k) {
        std::cout << noms[k] << " MEDIANE " << mediane[k] << " MAX " << maximum[k] << "\n";
    }

    // Le temps median le plus long designe le processeur qui limite.
    if (mediane[0] > mediane[1]) {
        std::cout << "LIMITE CARTE\n";
    } else if (mediane[1] > mediane[0]) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }

    return 0;
}
