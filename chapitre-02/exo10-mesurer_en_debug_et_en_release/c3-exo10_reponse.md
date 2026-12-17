# Chapitre 3 — Exercice 10 : mesurer en Debug et en Release

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Le programme : `src/main.cpp`

```cpp
#include <chrono>
#include <cmath>
#include <cstdio>

// Calcul lourd : on transforme 2 millions de points par une petite rotation,
// comme un moteur qui deplace des sommets. Le resultat est affiche pour que
// l'optimiseur ne puisse pas supprimer la boucle.
int main() {
    const int n = 2000000;
    const auto debut = std::chrono::steady_clock::now();

    double somme = 0.0;
    for (int i = 0; i < n; ++i) {
        const double angle = i * 0.0001;
        const double x = std::cos(angle) * i - std::sin(angle) * (n - i);
        const double z = std::sin(angle) * i + std::cos(angle) * (n - i);
        somme += std::sqrt(x * x + z * z);
    }

    const auto fin = std::chrono::steady_clock::now();
    const double ms = std::chrono::duration<double, std::milli>(fin - debut).count();
    std::printf("somme = %.3f\n", somme);
    std::printf("duree = %.2f ms\n", ms);
    return 0;
}
```

Le fichier de projet porte les filtres de l'exercice 3 : `config:Debug` (`optimize("Off")`, `symbols(True)`) et `config:Release` (`optimize("Speed")`, `symbols(False)`).

## Le rapport

Chaque configuration est lancée 10 fois de suite.

| Essai | Debug (ms) | Release (ms) |
| --- | --- | --- |
| 1 | 238.54 | 129.69 |
| 2 | 245.23 | 128.98 |
| 3 | 242.82 | 130.82 |
| 4 | 244.31 | 124.52 |
| 5 | 244.13 | 132.97 |
| 6 | 236.29 | 134.01 |
| 7 | 232.83 | 127.33 |
| 8 | 237.36 | 128.17 |
| 9 | 227.74 | 132.94 |
| 10 | 231.39 | 126.73 |
| **Médiane** | **237.95** | **129.33** |

Le Release est **1.84 fois plus rapide** que le Debug pour le même calcul (les deux affichent la même somme, 3246450480280.812).

## Laquelle m'aurait fait prendre une mauvaise décision ?

**La mesure en Debug.** Avec une image de 11 ms, elle dit que ce calcul coûte 238 ms, soit 21.6 images. J'en aurais conclu qu'il faut le diviser par 22 pour tenir dans une image, et j'aurais pu abandonner l'idée ou sacrifier autre chose. Or le casque exécutera la version Release, qui coûte 129 ms, soit 11.8 images : le calcul reste trop lourd, mais deux fois moins que ce que le Debug faisait croire. On ne mesure le budget qu'en Release.
