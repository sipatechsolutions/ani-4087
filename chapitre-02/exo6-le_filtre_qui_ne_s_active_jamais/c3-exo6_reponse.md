# Chapitre 3 — Exercice 6 : le filtre qui ne s'active jamais

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Le programme qui répond lui-même : `src/main.cpp`

```cpp
#include <cstdio>

// Le programme dit lui-meme s'il a recu la definition : jenga info ne le montre pas.
int main() {
#ifdef SALLE_FILTRE_ACTIF
    std::printf("SALLE_FILTRE_ACTIF : recue\n");
#else
    std::printf("SALLE_FILTRE_ACTIF : absente\n");
#endif
    return 0;
}
```

## Cas 1 : condition fausse sur ma machine

Je construis pour Windows, donc `system:Linux` est faux.

```python
from Jenga import *

with workspace("Salle"):
    configurations(["Debug", "Release"])
    targetoses([TargetOS.WINDOWS, TargetOS.LINUX])
    targetarchs([TargetArch.X86_64])

    with project("Salle"):
        consoleapp()
        language("C++")
        cppdialect("C++17")
        files(["src/**.cpp"])

        # Condition fausse sur ma machine (je construis pour Windows).
        with filter("system:Linux"):
            defines(["SALLE_FILTRE_ACTIF"])
```

Sortie du programme :

```text
SALLE_FILTRE_ACTIF : absente
```

## Cas 2 : condition vraie

Seule la ligne du filtre change : `with filter("system:Windows"):`.

```python
from Jenga import *

with workspace("Salle"):
    configurations(["Debug", "Release"])
    targetoses([TargetOS.WINDOWS, TargetOS.LINUX])
    targetarchs([TargetArch.X86_64])

    with project("Salle"):
        consoleapp()
        language("C++")
        cppdialect("C++17")
        files(["src/**.cpp"])

        # Condition vraie sur ma machine (je construis pour Windows).
        with filter("system:Windows"):
            defines(["SALLE_FILTRE_ACTIF"])
```

Sortie du programme :

```text
SALLE_FILTRE_ACTIF : recue
```

## `jenga info` ne voit pas la différence

J'ai enregistré la sortie de `jenga info` dans les deux cas et je les ai comparées avec `cmp` : elles sont **identiques**, octet pour octet. La commande n'affiche aucune définition, quel que soit le filtre. C'est le programme compilé, et lui seul, qui prouve que la définition est arrivée ou non.
