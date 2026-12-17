# Chapitre 3 — Exercice 14 : le filtre Android

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Le filtre ajouté

```python
        # Filtre Android : bibliotheques et definitions propres a Android.
        with filter("system:Android"):
            windowedapp()
            defines(["SALLE_ANDROID"])
            links(["android", "log", "EGL", "GLESv3"])
```

`android` donne l'activité native et l'accès aux ressources, `log` le journal (`__android_log_print`), `EGL` et `GLESv3` le contexte graphique et l'API de dessin.

## Première moitié : `jenga info` n'en apprend rien

J'ai enregistré `jenga info -v` avant et après l'ajout du filtre, et je les ai comparés avec `cmp` : les deux sorties sont **identiques**, octet pour octet. Voici le début de la sortie, la même dans les deux cas :

```text
[Loader] Loading workspace from C:\Users\patri\Documents\salle-vr\exo6\Salle.jenga
[Loader] Workspace 'Salle' post-processed.
============================ Jenga Workspace: Salle ============================

Location: C:\Users\patri\Documents\salle-vr\exo6
Entry file: C:\Users\patri\Documents\salle-vr\exo6\Salle.jenga
Configurations: Debug, Release
Platforms: Windows
Target OSes: Windows, Linux
Target Architectures: x86_64
Workspace toolchains: 


Projects
------------------------------------------------------------
Name    Kind         Language   Test   External
```

## Ce que dit une construction pour Android sur ma machine

```
jenga build --platform android-arm64
```

```text
Cannot create builder: No suitable toolchain found for Android arm64.
What Jenga looked for:
```

Suit la liste des compilateurs essayés, dont aucun ne vise Android.

## Comment je vérifierais qu'il s'active pour Android

Une fois le NDK installé, je lancerais `jenga build --platform android-arm64 --verbose` et je chercherais `-DSALLE_ANDROID` dans les commandes de compilation, et `-landroid -llog -lEGL -lGLESv3` dans l'édition de liens. Ou, plus simplement et comme à l'exercice 6, je ferais écrire par le programme, dans le journal Android, s'il a reçu `SALLE_ANDROID`.
