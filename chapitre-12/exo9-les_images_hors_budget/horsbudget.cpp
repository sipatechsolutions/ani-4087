// Chapitre 12 - Exercice 9 : les images hors budget
// Resume une serie de temps par image : moyenne, mediane, maximum, images
// hors budget, histogramme et plus longue serie hors budget.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

// Plus grand multiple de l inferieur ou egal a x (x peut etre negatif).
long long multipleInferieur(long long x, long long l) {
    long long q = x / l;
    if (x % l != 0 && x < 0) {
        --q;
    }
    return q * l;
}

int main() {
    long long budget = 0;
    long long l = 1;
    long long n = 0;
    std::cin >> budget >> l >> n;
    if (l < 1) {
        l = 1;
    }
    if (n < 0) {
        n = 0;
    }

    std::vector<long long> temps;
    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        if (!(std::cin >> t)) {
            break;
        }
        temps.push_back(t);
    }

    if (temps.empty()) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    const long long nb = static_cast<long long>(temps.size());

    long long somme = 0;
    long long horsBudget = 0;
    for (long long t : temps) {
        somme += t;
        // Une image egale au budget n'est pas hors budget.
        if (t > budget) {
            ++horsBudget;
        }
    }

    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());
    const long long mediane = tries[(tries.size() - 1) / 2];
    const long long minimum = tries.front();
    const long long maximum = tries.back();

    std::cout << "MOYENNE " << (somme / nb) << "\n";
    std::cout << "MEDIANE " << mediane << "\n";
    std::cout << "MAX " << maximum << "\n";
    std::cout << "HORS_BUDGET " << horsBudget << "\n";
    std::cout << "POUR_MILLE " << (horsBudget * 1000 / nb) << "\n";

    // Histogramme : classes [a, a + L), vides comprises, jusqu'au maximum.
    const long long debut = multipleInferieur(minimum, l);
    for (long long a = debut; a <= maximum; a += l) {
        long long compte = 0;
        for (long long t : temps) {
            if (t >= a && t < a + l) {
                ++compte;
            }
        }
        std::cout << "HISTO " << a << " " << compte << "\n";
    }

    // Plus longue serie d'images hors budget consecutives (la premiere si egalite).
    long long meilleureLongueur = 0;
    long long meilleurDebut = 0;
    long long longueur = 0;
    long long debutCourant = 0;
    for (std::size_t i = 0; i < temps.size(); ++i) {
        if (temps[i] > budget) {
            if (longueur == 0) {
                debutCourant = static_cast<long long>(i) + 1;
            }
            ++longueur;
            if (longueur > meilleureLongueur) {
                meilleureLongueur = longueur;
                meilleurDebut = debutCourant;
            }
        } else {
            longueur = 0;
        }
    }

    if (meilleureLongueur == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << meilleureLongueur << " DEBUT " << meilleurDebut << "\n";
    }

    return 0;
}
