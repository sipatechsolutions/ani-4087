# Chapitre 3 — Exercice 1 : le projet minimal

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Le fichier de projet : `Salle.jenga`

```python
from Jenga import *

# Fichier de projet minimal de la salle.
# Le programme ne fait rien : un main qui rend zero suffit.

with workspace("Salle"):
    configurations(["Debug", "Release"])
    targetoses([TargetOS.WINDOWS, TargetOS.LINUX, TargetOS.MACOS])
    targetarchs([TargetArch.X86_64])

    with project("Salle"):
        consoleapp()
        language("C++")
        cppdialect("C++20")
        files(["src/**/*.cpp"])
```

## La source : `src/main.cpp`

```cpp
// La salle - projet minimal.
// Le programme n'a rien a faire pour l'instant : il rend zero.

int main() {
    return 0;
}
```

## Sortie de `jenga build`

Commande lancée dans le dossier du projet, après suppression du dossier `Build/` :

```
jenga build
```

```text
Loading workspace...

Configuration: Debug
Target:        Windows x86_64
Toolchain:     clang-mingw

Build Order (1 projects):
  1. Salle [CONSOLE_APP]


╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Salle                                                           Kind: CONSOLE_APP  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)
✓   [1/1] Compiled: main.cpp
ℹ Linking...
✓ Built: Build\Bin\Debug-Windows\Salle\Salle.exe

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✓ Build Successful                                                             Time: 0.48s  │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                BUILD COMPLETED                                 
════════════════════════════════════════════════════════════════════════════════
Projects Built:  1/1
Time:           0.48s
Status:         ✓ SUCCESS
════════════════════════════════════════════════════════════════════════════════
```

## Ce que je lis dans cette sortie

- Jenga a choisi seul la configuration **Debug** (la première de `configurations`), la cible **Windows x86_64** (la machine hôte) et la toolchain **clang-mingw**. Aucune des trois n'est écrite dans le fichier.
- Le motif `src/**/*.cpp` a trouvé **1 fichier source**.
- L'exécutable est rangé dans `Build\Bin\Debug-Windows\Salle\Salle.exe` : le dossier de sortie suit la convention configuration-système-projet.
- Le programme, lancé ensuite, rend 0.
