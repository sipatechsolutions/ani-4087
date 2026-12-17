# Chapitre 3 — Exercice 4 : la dépendance retirée

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Le montage

Trois projets : `Maths` (bibliothèque statique, une fonction `Carre`), `Geometrie` (bibliothèque statique qui **appelle** `Carre`, donc qui dépend de `Maths`) et `Salle` (le programme, qui appelle `SurfaceCarre` de `Geometrie`).

```python
from Jenga import *

with workspace("Salle"):
    configurations(["Debug", "Release"])
    targetoses([TargetOS.WINDOWS, TargetOS.LINUX])
    targetarchs([TargetArch.X86_64])

    # Module de base : ne depend de rien.
    with project("Maths"):
        staticlib()
        language("C++")
        cppdialect("C++17")
        files(["Maths/src/**.cpp"])
        includedirs(["Maths/include"])

    # Module qui depend lui-meme de Maths.
    with project("Geometrie"):
        staticlib()
        language("C++")
        cppdialect("C++17")
        files(["Geometrie/src/**.cpp"])
        includedirs(["Geometrie/include", "Maths/include"])
        dependson(["Maths"])

    with project("Salle"):
        consoleapp()
        language("C++")
        cppdialect("C++17")
        files(["src/**.cpp"])
        includedirs(["Geometrie/include"])
        dependson(["Geometrie", "Maths"])
        links(["Geometrie", "Maths"])
```

Avec ce fichier, les trois projets se construisent et le programme rend 0.

## Le retrait

Dans le projet `Salle`, j'ai retiré `Maths` de la liste :

```python
        dependson(["Geometrie"])
        links(["Geometrie"])
```

## Le message d'erreur exact, en entier

```text
Loading workspace...

Configuration: Debug
Target:        Windows x86_64
Toolchain:     clang-mingw

Build Order (3 projects):
  1. Maths [STATIC_LIB] → 
  2. Geometrie [STATIC_LIB] (depends: Maths) → 
  3. Salle [CONSOLE_APP] (depends: Geometrie)


╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Maths                                                            Kind: STATIC_LIB  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)
✓   [1/1] Compiled: Maths.cpp
ℹ Linking...
✓ Built: Build\Lib\Debug-Windows\Maths\Maths.lib

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✓ Build Successful                                                             Time: 0.25s  │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

╔══════════════════════════════════════════════════════════════════════════════════════════════╗
║  Project: Geometrie                                                        Kind: STATIC_LIB  ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝

ℹ Found 1 source file(s)
✓   [1/1] Compiled: Geometrie.cpp
ℹ Linking...
✓ Built: Build\Lib\Debug-Windows\Geometrie\Geometrie.lib

┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✓ Build Successful                                                             Time: 0.19s  │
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
║ C:\Users\patri\Documents\salle-vr\exo4\Build\Lib\Debug-Windows\Geometrie\Geometrie.lib(Geome ║
║ trie_src_Geometrie.obj): in function `SurfaceCarre(int)':                                    ║
║ C:\Users\patri\Documents\salle-vr\exo4\Geometrie\src/Geometrie.cpp:3:(.text+0xd): undefined  ║
║ reference to `Carre(int)'                                                                    ║
║ clang++: error: linker command failed with exit code 1 (use -v to see invocation)            ║
╚══════════════════════════════════════════════════════════════════════════════════════════════╝✗ Link failed: Build\Bin\Debug-Windows\Salle\Salle.exe


┌──────────────────────────────────────────────────────────────────────────────────────────────┐
│  ✗ Build Failed                                                                 Time: 0.46s  │
│ Errors: 2  | Failed files: 1                                                                 │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                  BUILD FAILED                                  
════════════════════════════════════════════════════════════════════════════════
Projects Built:  2/3
Failed:         1
Errors:         2
Time:           0.90s
Status:         ✗ FAILURE
════════════════════════════════════════════════════════════════════════════════

Echecs (1) — a corriger :
  ✗ Salle
```

## À quelle étape appartient-il ?

**À l'édition de liens.** Trois indices le montrent :

1. Les deux bibliothèques et `main.cpp` sont **compilés sans erreur** (`Compiled: main.cpp`, `Built: ...Geometrie.lib`). Le préprocesseur et le compilateur ont donc fini leur travail.
2. L'erreur arrive après `Linking...`, et le message vient de `ld`, le lieur : `undefined reference to 'Carre(int)'`, puis `clang++: error: linker command failed`.
3. `undefined reference` veut dire qu'un fichier objet (`Geometrie_src_Geometrie.obj`, dans `Geometrie.lib`) appelle un symbole que personne ne fournit. `Geometrie.lib` contient bien l'appel à `Carre`, mais pas le code de `Carre` : ce code est dans `Maths.lib`, que je ne lie plus.

Ce qui m'a surpris : Jenga construit quand même `Maths`, qui reste dans l'ordre de construction parce que `Geometrie` en dépend. Mais il ne l'ajoute pas tout seul à l'édition de liens du programme : le module indirect doit être nommé dans la liste du programme. C'est le même piège que celui que le commentaire du fichier de NKXRDemo décrit pour NKGLSlang et NKSPIRVCross.
