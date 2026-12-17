# Chapitre 3 — Exercice 5 : le define qui manque

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## L'en-tête : `include/Salle.h`

```cpp
#pragma once

// Classe complete seulement si SALLE_COMPLETE est defini ; sinon, coquille vide.
#ifdef SALLE_COMPLETE
class Salle {
public:
    Salle(int longueur, int largeur) : mLongueur(longueur), mLargeur(largeur) {}
    int Surface() const { return mLongueur * mLargeur; }

private:
    int mLongueur;
    int mLargeur;
};
#else
class Salle {};
#endif
```

## Le programme : `src/main.cpp`

```cpp
#include <cstdio>
#include "Salle.h"

int main() {
    Salle salle(445, 160);
    std::printf("Surface : %d cm2\n", salle.Surface());
    return 0;
}
```

## Le fichier de projet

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
        includedirs(["include"])
        defines(["SALLE_COMPLETE"])
```

Pour le second essai, la ligne `defines(["SALLE_COMPLETE"])` est mise en commentaire, sans autre changement.

## Premier message : avec le define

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
│  ✓ Build Successful                                                             Time: 0.60s  │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                BUILD COMPLETED                                 
════════════════════════════════════════════════════════════════════════════════
Projects Built:  1/1
Time:           0.60s
Status:         ✓ SUCCESS
════════════════════════════════════════════════════════════════════════════════
```

Le programme affiche :

```text
Surface : 71200 cm2
```

## Second message : sans le define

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

╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║                                 Compilation Error: main.cpp                                  ║
╠══════════════════════════════════════════════════════════════════════════════════════════════╣
║ C:\Users\patri\Documents\salle-vr\exo5\src\main.cpp:5:11: error: no matching constructor for ║
║ initialization of 'Salle'                                                                    ║
║     5 |     Salle salle(445, 160);                                                           ║
║       |           ^     ~~~~~~~~                                                             ║
║ C:\Users\patri\Documents\salle-vr\exo5\include/Salle.h:15:7: note: candidate constructor     ║
║ (the implicit copy constructor) not viable: requires 1 argument, but 2 were provided         ║
║    15 | class Salle {};                                                                      ║
║       |       ^~~~~                                                                          ║
║ C:\Users\patri\Documents\salle-vr\exo5\include/Salle.h:15:7: note: candidate constructor     ║
║ (the implicit move constructor) not viable: requires 1 argument, but 2 were provided         ║
║    15 | class Salle {};                                                                      ║
║       |       ^~~~~                                                                          ║
║ C:\Users\patri\Documents\salle-vr\exo5\include/Salle.h:15:7: note: candidate constructor     ║
║ (the implicit default constructor) not viable: requires 0 arguments, but 2 were provided     ║
║ C:\Users\patri\Documents\salle-vr\exo5\src\main.cpp:6:45: error: no member named 'Surface'   ║
║ in 'Salle'                                                                                   ║
║     6 |     std::printf("Surface : %d cm2\n", salle.Surface());                              ║
║       |                                       ~~~~~ ^                                        ║
║ 2 errors generated.                                                                          ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

✗ ✗ Compilation failed: C:\Users\patri\Documents\salle-vr\exo5\src\main.cpp

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✗ Build Failed                                                                 Time: 0.22s  │
│ Errors: 2  | Failed files: 1                                                                 │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                  BUILD FAILED                                  
════════════════════════════════════════════════════════════════════════════════
Projects Built:  0/1
Failed:         1
Errors:         2
Time:           0.22s
Status:         ✗ FAILURE
════════════════════════════════════════════════════════════════════════════════

Echecs (1) — a corriger :
  ✗ Salle
```

## Lequel aurais-je su diagnostiquer sans cet exercice ?

Le **premier** : `Build Successful` ne demande aucun diagnostic.

Le second, je ne l'aurais pas su diagnostiquer seul. Le compilateur dit `no member named 'Surface' in 'Salle'` et `no matching constructor`, alors que j'ai la classe sous les yeux, avec son constructeur et sa méthode `Surface`. J'aurais cherché une faute de frappe ou un mauvais `#include`. Le message ne parle jamais du define, et il ne peut pas en parler : le préprocesseur a retiré la classe complète avant que le compilateur la voie. Le seul indice est `Salle.h:15:7`, qui pointe sur `class Salle {};` (la coquille vide), et pas sur la classe que je croyais utiliser.
