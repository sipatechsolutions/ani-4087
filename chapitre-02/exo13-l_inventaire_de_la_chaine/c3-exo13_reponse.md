# Chapitre 3 — Exercice 13 : l'inventaire de la chaîne

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Le tableau `Available Toolchains` de `jenga info -v`, en entier

```text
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
```

## Ce qui est présent

- **clang 22.1.8 et gcc, de MSYS2 UCRT64** (`C:\msys64\ucrt64\bin`). Ils apparaissent sous plusieurs noms (`host-clang`, `clang-mingw`, `msys2-ucrt64-clang`...), mais ce sont toujours les deux mêmes compilateurs, `clang++.exe` et `g++.exe`, avec `libstdc++`.
- **Une toolchain croisée vers Linux** (`clang-cross-linux`), qui réutilise le même `clang++.exe`.

## Ce qui manque

- **Le compilateur de Microsoft (MSVC, `cl.exe`)** : absent. Jenga le dit quand il échoue (`cl: not found in PATH`).
- **De quoi construire vraiment pour Linux** : la colonne bibliothèque standard de `clang-cross-linux` est vide. À l'essai (exercice 8), la compilation échoue sur `fatal error: 'cstdio' file not found`. Il manque un sysroot Linux, ou WSL, ou une vraie machine Linux.
- **Toute la chaîne Android** : aucune toolchain Android n'est listée. Il manque le NDK Android (le compilateur), le SDK Android (les outils de paquet et `adb`) et un JDK (`keytool`, pour la clé de signature). Ni `adb`, ni `keytool`, ni `java` ne sont trouvés sur ma machine.
- **zig** (`zig-cc`, `zig-c++`), que certains exemples Jenga utilisent pour Linux : absent.

Pour la suite du chapitre, je dois donc installer un JDK, le SDK Android avec ses outils en ligne de commande, et le NDK Android.
