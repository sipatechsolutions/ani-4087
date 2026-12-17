# Chapitre 3 — Exercice 9 : le chemin qui ne désigne rien

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Les deux lignes modifiées

```python
        files(["src/**.cpp", "shaders/**.glsl"])          # aucun dossier shaders/
        includedirs(["include", "dossier_inexistant"])    # ce dossier n'existe pas
```

## Ce qu'en dit `jenga info`

```text
============================ Jenga Workspace: Salle ============================

Location: C:\Users\patri\Documents\salle-vr\exo9
Entry file: C:\Users\patri\Documents\salle-vr\exo9\Salle.jenga
Configurations: Debug, Release
Platforms: Windows
Target OSes: Windows, Linux
Target Architectures: x86_64
Workspace toolchains: 


Projects
------------------------------------------------------------
Name    Kind         Language   Test   External
===============================================
Salle   ConsoleApp   C++        No     No
```

La suite (la table des toolchains) est identique à celle de l'exercice 2.

**Rien** : pas un mot sur `shaders/**.glsl` ni sur `dossier_inexistant`.

## Ce qu'en dit `jenga build`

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
│  ✓ Build Successful                                                             Time: 0.56s  │
└──────────────────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
                                BUILD COMPLETED                                 
════════════════════════════════════════════════════════════════════════════════
Projects Built:  1/1
Time:           0.56s
Status:         ✓ SUCCESS
════════════════════════════════════════════════════════════════════════════════
```

**Rien non plus** : `Found 1 source file(s)` et `Build Successful`. Le motif qui ne trouve rien est ignoré en silence. Le dossier inexistant est transmis au compilateur, qui ne dit rien tant qu'aucun `#include` n'y cherche de fichier.

## Lequel m'aurait fait gagner du temps ?

Aucun des deux ne signale l'erreur. Mais `jenga build` donne un indice que `jenga info` ne donne pas : le nombre de la ligne **`Found 1 source file(s)`**. Si j'attends 5 fichiers et que je lis 1, je sais que mon motif ne désigne pas ce que je crois. C'est donc `jenga build` qui m'aurait fait gagner du temps, à condition de lire ce nombre à chaque construction.

Pour le dossier d'en-têtes, aucun des deux n'aide. Je ne le découvrirai qu'au premier `#include` qui échoue, avec un message `file not found` qui ne parlera pas de `includedirs`.
