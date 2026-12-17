# Chapitre 3 — Exercice 2 : `jenga info` avant le build

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Sortie de `jenga info`

Commande lancée dans le dossier du projet de l'exercice 1 :

```
jenga info
```

```text
============================ Jenga Workspace: Salle ============================

Location: C:\Users\patri\Documents\salle-vr\exo1
Entry file: C:\Users\patri\Documents\salle-vr\exo1\Salle.jenga
Configurations: Debug, Release
Platforms: Windows
Target OSes: Windows, Linux, macOS
Target Architectures: x86_64
Workspace toolchains: 


Projects
------------------------------------------------------------
Name    Kind         Language   Test   External
===============================================
Salle   ConsoleApp   C++        No     No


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

## Ce que la sortie m'apprend et que le fichier ne disait pas

1. **Une seule plateforme est réellement disponible : `Platforms: Windows`.** Le fichier déclare trois systèmes (`Target OSes: Windows, Linux, macOS`), mais cette machine ne sait construire que pour Windows. Le fichier dit ce que je *veux*, `jenga info` dit ce que la machine *peut*.
2. **Sept toolchains sont détectées sur ma machine**, avec le chemin exact de chaque compilateur (`C:\msys64\ucrt64\bin\clang++.exe`, `g++.exe`...) et la bibliothèque standard utilisée (`libstdc++`). Le fichier de projet ne nomme aucun compilateur.
3. **Il existe une toolchain vers Linux (`clang-cross-linux`)**, mais sa colonne bibliothèque standard est vide : c'est le signe qu'il lui manque quelque chose. Je l'ai vérifié à l'exercice 8 : elle ne trouve pas `<cstdio>`.
4. **`Workspace toolchains:` est vide** : mon fichier n'impose aucune toolchain, donc c'est Jenga qui choisit au moment du build. Il a pris `clang-mingw`, mais `jenga info` ne le dit pas : il faut lancer le build pour le voir.
5. **Le type et le langage du projet** (`ConsoleApp`, `C++`), et le fait qu'il n'est ni un test ni un projet externe.

## Ce que `jenga info` ne montre pas

Il n'affiche ni la liste réelle des fichiers trouvés par `files`, ni les defines, ni les options de compilation, ni les filtres. J'ai lu le code de la commande (`Jenga/Commands/Info.py`) : elle charge le workspace, puis affiche seulement les champs généraux, la table des projets et les toolchains détectées. Pour savoir ce qui est réellement compilé, il faut lancer `jenga build`.
