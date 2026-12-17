# Chapitre 3 — Démonstration 3 : la coquille vide

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## L'en-tête : `Piece/include/Piece.h`

```cpp
#pragma once

// Classe complete si PIECE_COMPLETE est defini, coquille vide sinon.
#ifdef PIECE_COMPLETE
class Piece {
public:
    Piece(int longueur, int largeur);
    int Surface() const;

private:
    int mLongueur;
    int mLargeur;
};
#else
class Piece {
public:
    Piece(int, int) {}
    int Surface() const { return 0; }
};
#endif
```

## Son implémentation : `Piece/src/Piece.cpp`

```cpp
#include "Piece.h"

// Le corps n'existe que si la bibliotheque est compilee AVEC le define.
#ifdef PIECE_COMPLETE
Piece::Piece(int longueur, int largeur) : mLongueur(longueur), mLargeur(largeur) {}
int Piece::Surface() const { return mLongueur * mLargeur; }
#endif
```

## Le programme et le projet

```cpp
#include <cstdio>
#include "Piece.h"

int main() {
    Piece piece(445, 160);
    std::printf("Surface : %d cm2\n", piece.Surface());
    return 0;
}
```

```python
from Jenga import *

with workspace("Salle"):
    configurations(["Debug", "Release"])
    targetoses([TargetOS.WINDOWS, TargetOS.LINUX])
    targetarchs([TargetArch.X86_64])

    # La bibliotheque est compilee SANS le define : elle voit la coquille.
    with project("Piece"):
        staticlib()
        language("C++")
        cppdialect("C++17")
        files(["Piece/src/**.cpp"])
        includedirs(["Piece/include"])

    # Le programme est compile AVEC le define : il voit la classe complete.
    with project("Salle"):
        consoleapp()
        language("C++")
        cppdialect("C++17")
        files(["src/**.cpp"])
        includedirs(["Piece/include"])
        defines(["PIECE_COMPLETE"])
        dependson(["Piece"])
        links(["Piece"])
```

Comme `NK_RHI_VK_ENABLED` dans NKXRDemo, le define n'est posé que sur le programme. La bibliothèque `Piece` est compilée sans lui.

## Le même en-tête ne déclare pas la même classe

Voici ce que le compilateur reçoit réellement après le préprocesseur (`clang++ -E`).

Avec `-DPIECE_COMPLETE`, ce que voit `main.cpp` :

```cpp
class Piece {
public:
    Piece(int longueur, int largeur);
    int Surface() const;
private:
    int mLongueur;
    int mLargeur;
};
```

Sans le define, ce que voit `Piece.cpp` :

```cpp
class Piece {
public:
    Piece(int, int) {}
    int Surface() const { return 0; }
};
```

Ce sont deux classes différentes qui portent le même nom. L'une déclare un constructeur et `Surface()` sans les définir, et a deux champs. L'autre définit tout dans l'en-tête et n'a aucun champ.

## L'erreur obtenue

```text
Loading workspace...

Configuration: Debug
Target:        Windows x86_64
Toolchain:     clang-mingw

Build Order (2 projects):
  1. Piece [STATIC_LIB] → 
  2. Salle [CONSOLE_APP] (depends: Piece)


╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Piece                                                            Kind: STATIC_LIB  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)
✓   [1/1] Compiled: Piece.cpp
ℹ Linking...
✓ Built: Build\Lib\Debug-Windows\Piece\Piece.lib

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✓ Build Successful                                                             Time: 0.23s  │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Salle                                                           Kind: CONSOLE_APP  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)
✓   [1/1] Compiled: main.cpp
ℹ Linking...
╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║                                Compilation Error: Link Failed                                ║
╠══════════════════════════════════════════════════════════════════════════════════════════════╣
║ C:/msys64/ucrt64/bin/ld:                                                                     ║
║ C:\Users\patri\Documents\salle-vr\demo3\Build\Obj\Debug-Windows\Salle\src_main.obj: in       ║
║ function `main':                                                                             ║
║ C:\Users\patri\Documents\salle-vr\demo3\src/main.cpp:5:(.text+0x26): undefined reference to  ║
║ `Piece::Piece(int, int)'                                                                     ║
║ C:/msys64/ucrt64/bin/ld:                                                                     ║
║ C:\Users\patri\Documents\salle-vr\demo3\src/main.cpp:6:(.text+0x2f): undefined reference to  ║
║ `Piece::Surface() const'                                                                     ║
║ clang++: error: linker command failed with exit code 1 (use -v to see invocation)            ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✗ Build Failed                                                                 Time: 0.55s  │
│ Errors: 3  | Failed files: 1                                                                 │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                  BUILD FAILED                                  ✗ Link failed: Build\Bin\Debug-Windows\Salle\Salle.exe

════════════════════════════════════════════════════════════════════════════════
Projects Built:  1/2
Failed:         1
Errors:         3
Time:           0.78s
Status:         ✗ FAILURE
════════════════════════════════════════════════════════════════════════════════

Echecs (1) — a corriger :
  ✗ Salle
```

## Pourquoi c'est le lieur qui proteste, et pas le compilateur

Le compilateur travaille **sur un fichier `.cpp` à la fois**, et chaque fichier est correct de son côté :

- `main.cpp` voit la classe complète, avec un constructeur et `Surface()` *déclarés*. Le compilateur a le droit de les appeler sans voir leur corps : il laisse un trou, « à trouver ailleurs », et compile sans erreur.
- `Piece.cpp`, compilé sans le define, voit la coquille. Son `#ifdef PIECE_COMPLETE` est faux, donc il ne contient aucun code. Il compile aussi sans erreur, et la bibliothèque est vide :

```text
nm -C Build/Lib/Debug-Windows/Piece/Piece.lib

Piece_src_Piece.obj:
0000000000000000 b .bss
0000000000000000 d .data
0000000000000000 N .debug$S
0000000000000000 n .llvm_addrsig
0000000000000000 t .text
0000000000000000 a @feat.00
nm -C Build/Obj/Debug-Windows/Salle/src_main.obj | grep Piece
                 U Piece::Piece(int, int)
                 U Piece::Surface() const
```

`U` veut dire « utilisé, non défini ». Seul le lieur rassemble les morceaux. C'est donc lui qui découvre que les deux trous de `main.obj` ne sont remplis par aucun fichier : `undefined reference to 'Piece::Piece(int, int)'`. Aucun des deux passages du compilateur ne pouvait savoir que l'autre fichier avait lu une autre classe. Et le message ne parle jamais du define : il faut savoir que l'en-tête a deux visages.
