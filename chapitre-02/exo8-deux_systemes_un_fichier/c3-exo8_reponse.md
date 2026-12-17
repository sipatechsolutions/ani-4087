# Chapitre 3 — Exercice 8 : deux systèmes, un fichier

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Les deux filtres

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

        with filter("system:Windows"):
            defines(["WIN32_LEAN_AND_MEAN", "SALLE_WINDOWS"])
            links(["user32", "gdi32", "opengl32"])

        with filter("system:Linux"):
            defines(["SALLE_LINUX"])
            links(["pthread", "dl", "X11", "GL"])
```

Les bibliothèques reprennent celles du fichier de NKXRDemo pour une fenêtre OpenGL : `user32`, `gdi32` et `opengl32` sous Windows ; `pthread`, `X11` et `GL` sous Linux, plus `dl` pour charger des bibliothèques pendant l'exécution.

## Ce que j'ai pu vérifier

Sous Windows, chez moi, ce fichier se construit tel quel (`jenga build`) :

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
│  ✓ Build Successful                                                             Time: 0.75s  │
└──────────────────────────────────────────────────────────────────────────────────────────────┘
════════════════════════════════════════════════════════════════════════════════
                                BUILD COMPLETED                                 
════════════════════════════════════════════════════════════════════════════════
Projects Built:  1/1
Time:           0.75s
Status:         ✓ SUCCESS
════════════════════════════════════════════════════════════════════════════════
```

J'ai aussi essayé de construire pour Linux **depuis ma machine**, avec `jenga build --platform linux-x86_64`. Jenga choisit la toolchain `clang-cross-linux`, puis échoue dès le premier `#include` :

```text
Loading workspace...

Configuration: Debug
Target:        Linux x86_64
Toolchain:     clang-cross-linux

Build Order (1 projects):
  1. Salle [CONSOLE_APP]


╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Salle                                                           Kind: CONSOLE_APP  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)

╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║                                 Compilation Error: main.cpp                                  ║
╠══════════════════════════════════════════════════════════════════════════════════════════════╣
║ C:\Users\patri\Documents\salle-vr\exo8\src\main.cpp:1:10: fatal error: 'cstdio' file not     ║
║ found                                                                                        ║
║     1 | #include <cstdio>                                                                    ║
║       |          ^~~~~~~~                                                                    ║
║ 1 error generated.                                                                           ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

✗ ✗ Compilation failed: C:\Users\patri\Documents\salle-vr\exo8\src\main.cpp

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✗ Build Failed                                                                 Time: 0.14s  │
│ Errors: 2  | Failed files: 1                                                                 │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                  BUILD FAILED                                  
════════════════════════════════════════════════════════════════════════════════
Projects Built:  0/1
Failed:         1
Errors:         2
Time:           0.14s
Status:         ✗ FAILURE
════════════════════════════════════════════════════════════════════════════════

Echecs (1) — a corriger :
  ✗ Salle
```

Il manque à ma machine les en-têtes et les bibliothèques d'un système Linux (un « sysroot »). La colonne vide de `clang-cross-linux` dans `jenga info` l'annonçait.

## Ce que je n'ai pas pu vérifier

- Je n'ai pas de machine Linux, et WSL n'est pas installé sur mon PC. Aucun camarade n'a encore construit le projet chez lui : **la partie Linux n'est donc pas vérifiée**.
- En particulier, je ne sais pas si `X11` et `GL` sont installés sur la machine d'un camarade (paquets `libx11-dev` et `libgl-dev` sous Ubuntu).
- Je ne sais pas non plus si le filtre `system:Linux` s'active bien là-bas. Pour le prouver, il faudrait reprendre le programme de l'exercice 6, qui affiche s'il a reçu `SALLE_LINUX`.
