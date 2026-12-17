// Chapitre 14 - Exercice 9 : les distances reglees
// Le gain d'une source selon sa distance, pour les quatre modeles
// d'attenuation d'un module audio, et l'ecart de gain de chaque reglage.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Reglage {
    std::string modele;
    long long min;
    long long max;
    long long chute;  // en centiemes
};

double Borner(double g) {
    return std::min(1.0, std::max(0.0, g));
}

double Gain(const Reglage &reg, long long dist) {
    const double c = reg.chute / 100.0;
    const double d = static_cast<double>(dist);
    const double mn = static_cast<double>(reg.min);
    const double mx = static_cast<double>(reg.max);

    if (reg.modele == "INVERSE") {
        if (dist < reg.min) {
            return 1.0;
        }
        if (dist > reg.max) {
            return 0.0;  // ce modele coupe le son au-dela de max
        }
        return mn / (mn + c * (d - mn));
    }
    if (reg.modele == "LINEAIRE") {
        return Borner(1.0 - c * (d - mn) / (mx - mn));
    }
    if (reg.modele == "EXPONENTIEL") {
        if (dist < reg.min) {
            return 1.0;
        }
        return Borner(std::pow(d / mn, -c));  // ne coupe pas au-dela de max
    }
    return 1.0;  // AUCUN
}

// Affiche une valeur en milliemes, avec trois chiffres apres le point.
void AfficherMilliemes(long long m) {
    std::printf("%lld.%03lld", m / 1000, m % 1000);
}

int main() {
    long long k = 0;
    if (!(std::cin >> k) || k < 0) {
        k = 0;
    }

    std::vector<Reglage> reglages;
    for (long long i = 0; i < k; ++i) {
        Reglage reg;
        if (!(std::cin >> reg.modele >> reg.min >> reg.max >> reg.chute)) {
            break;
        }
        reglages.push_back(reg);
    }

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }
    std::vector<long long> distances;
    for (long long i = 0; i < n; ++i) {
        long long d = 0;
        if (!(std::cin >> d)) {
            break;
        }
        distances.push_back(d);
    }

    for (std::size_t i = 0; i < reglages.size(); ++i) {
        const long long numero = static_cast<long long>(i) + 1;
        long long plusGrand = 0;
        long long plusPetit = 0;
        bool premier = true;

        for (long long dist : distances) {
            // Gain arrondi au millieme : l'ecart se calcule sur ces valeurs affichees.
            const long long g = std::llround(Gain(reglages[i], dist) * 1000.0);
            if (premier || g > plusGrand) {
                plusGrand = g;
            }
            if (premier || g < plusPetit) {
                plusPetit = g;
            }
            premier = false;

            std::printf("%lld %lld ", numero, dist);
            AfficherMilliemes(g);
            std::printf("\n");
        }

        std::printf("%lld ECART ", numero);
        AfficherMilliemes(plusGrand - plusPetit);
        std::printf("\n");
    }
    return 0;
}
