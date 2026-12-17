# Chapitre 3 — Démonstration 1 : info contre build

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## L'erreur introduite (une seule)

Dans le projet de l'exercice 4, j'ai mal orthographié le nom du module `Geometrie` dans la liste du programme :

```python
        dependson(["Geometri", "Maths"])
```

## Sortie de `jenga build`, en entier

```text
Loading workspace...
⚠ Project 'Salle' depends on unknown project 'Geometri'. 'Geometri' n'est pas un projet de cet espace. Si c'est un module d'un kit Nkentseu, ne le mettez pas dans dependson() : chargez le kit en tete du .jenga (loadkit("R3D")) et appelez sa fonction d'usage dans le projet (par exemple user3d()). Kits charges : aucun (pas de loadkit).

Configuration: Debug
Target:        Windows x86_64
Toolchain:     clang-mingw

Build Order (3 projects):
  1. Maths [STATIC_LIB] → 
  2. Geometrie [STATIC_LIB] (depends: Maths) → 
  3. Salle [CONSOLE_APP] (depends: Maths)


╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Maths                                                            Kind: STATIC_LIB  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)
✓   [1/1] Compiled: Maths.cpp
ℹ Linking...
✓ Built: Build\Lib\Debug-Windows\Maths\Maths.lib

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✓ Build Successful                                                             Time: 0.22s  │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Geometrie                                                        Kind: STATIC_LIB  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)
✓   [1/1] Compiled: Geometrie.cpp
ℹ Linking...
✓ Built: Build\Lib\Debug-Windows\Geometrie\Geometrie.lib

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✓ Build Successful                                                             Time: 0.17s  │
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
║ C:/msys64/ucrt64/bin/ld: cannot find -lGeometrie: No such file or directory                  ║
║ clang++: error: linker command failed with exit code 1 (use -v to see invocation)            ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝✗ Link failed: Build\Bin\Debug-Windows\Salle\Salle.exe


┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✗ Build Failed                                                                 Time: 0.40s  │
│ Errors: 1  | Failed files: 1                                                                 │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                  BUILD FAILED                                  
════════════════════════════════════════════════════════════════════════════════
Projects Built:  2/3
Failed:         1
Errors:         1
Time:           0.78s
Status:         ✗ FAILURE
════════════════════════════════════════════════════════════════════════════════

Echecs (1) — a corriger :
  ✗ Salle


┌──────────────────────────────────────────────────────────────────────────────┐
│ WARNINGS (1)                                                                 │
├──────────────────────────────────────────────────────────────────────────────┤
│   1. Project 'Salle' depends on unknown project 'Geometri'. 'Geometri' n'est │
│      pas un projet de cet espace. Si c'est un module d'un kit Nkentseu, ne le│
│      mettez pas dans dependson() : chargez le kit en tete du .jenga          │
│      (loadkit("R3D")) et appelez sa fonction d'usage dans le projet (par     │
│      exemple user3d()). Kits charges : aucun (pas de loadkit).               │
└──────────────────────────────────────────────────────────────────────────────┘
```

## Sortie de `jenga info`, en entier

```text
============================ Jenga Workspace: Salle ============================

Location: C:\Users\patri\Documents\salle-vr\exo4
Entry file: C:\Users\patri\Documents\salle-vr\exo4\Salle.jenga
Configurations: Debug, Release
Platforms: Windows
Target OSes: Windows, Linux
Target Architectures: x86_64
Workspace toolchains: 


Projects
------------------------------------------------------------
Name        Kind         Language   Test   External
===================================================
Maths       StaticLib    C++        No     No
Geometrie   StaticLib    C++        No     No
Salle       ConsoleApp   C++        No     No


Available Toolchains
------------------------------------------------------------
Name                 Family   Target OS   Arch     Env  
========================================================
host-clang           clang    Windows     x86_64   mingw
host-gcc             gcc      Windows     x86_64   mingw
clang-mingw          clang    Windows     x86_64   mingw
mingw                gcc      Windows     x86_64   mingw
clang-cross-linux    clang    Linux       x86_64   gnu
msys2-ucrt64-clang   clang    Windows     x86_64   mingw
msys2-ucrt64-gcc     gcc      Windows     x86_64   mingw

Toolchain compilers:
  host-clang | C:\msys64\ucrt64\bin\clang++.exe | libstdc++
  host-gcc | C:\msys64\ucrt64\bin\g++.exe | libstdc++
  clang-mingw | C:\msys64\ucrt64\bin\clang++.exe | libstdc++
  mingw | C:\msys64\ucrt64\bin\x86_64-w64-mingw32-g++.exe | libstdc++
  clang-cross-linux | C:\msys64\ucrt64\bin\clang++.exe | 
  msys2-ucrt64-clang | C:\msys64\ucrt64\bin\clang++.exe | libstdc++
  msys2-ucrt64-gcc | C:\msys64\ucrt64\bin\g++.exe | libstdc++


Daemon
------------------------------------------------------------
Status: Not running
```

## Laquelle désigne la cause ?

**`jenga build`**, dès sa deuxième ligne :

```text
⚠ Project 'Salle' depends on unknown project 'Geometri'. 'Geometri' n'est pas un projet de cet espace.
```

L'erreur du bas (`ld: cannot find -lGeometrie`) n'est qu'une conséquence. Elle cite en plus le bon nom, `Geometrie`, celui de `links`, ce qui égare. La vraie cause est l'avertissement du haut, répété dans le cadre `WARNINGS` tout en bas.

`jenga info` ne dit rien : il liste les trois projets, rend le code 0, et ne mentionne jamais `Geometri`.

## Ne sait-il pas, ou ne regarde-t-il pas là ?

**Il ne regarde pas là.** J'ai lu le code de la commande (`Jenga/Commands/Info.py`). `jenga info` charge le fichier, puis il affiche seulement les champs du workspace (emplacement, configurations, systèmes) et, pour chaque projet, son nom, son type, son langage et deux cases oui/non. Ensuite il détecte les compilateurs de la machine. Il ne parcourt jamais les listes `dependson`.

La vérification « ce nom est-il un projet de cet espace ? » se fait au moment de calculer l'ordre de construction, et seul `jenga build` fait ce calcul. L'information était à portée de `jenga info`, puisqu'il charge le fichier, mais il ne la lit pas.
