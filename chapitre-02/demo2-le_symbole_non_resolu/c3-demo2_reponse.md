# Chapitre 3 — Démonstration 2 : le symbole non résolu

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

Je reprends le projet de l'exercice 4 : `Salle` → `Geometrie` → `Maths`. J'ai retiré `Maths` de `dependson` et de `links` dans le projet `Salle`.

## L'erreur, en entier, sans coupure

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

## La seule information qui désigne le module manquant

```text
undefined reference to `Carre(int)'
```

C'est le nom de la fonction qui manque. Je cherche ensuite qui définit `Carre` : c'est `Maths.cpp`, donc le module manquant est `Maths`.

## Les trois questions

1. **Combien de lignes ?** La sortie de la construction en fait 74. L'information utile tient en une seule ligne, coupée en deux par le cadre : `undefined` en fin de ligne, `reference to 'Carre(int)'` au début de la suivante.
2. **Où est-elle ?** Au **milieu**, après une quarantaine de lignes de projets construits avec succès, et avant le résumé `BUILD FAILED`, qui ne dit que `Echecs : Salle`.
3. **La ligne que je chercherai en premier** : celle qui contient **`undefined reference to`**. Ce qui la suit est le symbole que personne ne fournit. Le fichier cité juste avant (`Geometrie.lib(...)`) dit qui l'appelle, pas qui devrait le fournir. Je dois donc chercher la bibliothèque qui *définit* ce symbole, et l'ajouter.
