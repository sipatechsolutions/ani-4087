# Chapitre 3 — Exercice 3 : les deux configurations

Machine : PC portable Windows 10 Famille (Intel Core i5-2450M), Jenga 2.12.1, clang 22.1.8 (MSYS2 UCRT64). Les sorties ci-dessous sont copiées telles quelles depuis le terminal (couleurs retirées, bannière JENGA retirée).

## Le piège rencontré d'abord

Avec le fichier de l'exercice 1, Debug et Release donnaient **exactement le même exécutable : 40 998 octets** dans les deux cas. Le fichier déclarait les deux configurations par leur nom, mais rien ne disait ce qui les distingue. J'ai donc ajouté les deux filtres :

```python
        with filter("config:Debug"):
            defines(["_DEBUG"])
            optimize("Off")
            symbols(True)

        with filter("config:Release"):
            defines(["NDEBUG"])
            optimize("Speed")
            symbols(False)
```

## Mesures

Chaque construction est faite après suppression du dossier `Build/`, trois fois par configuration. Le temps est celui qu'affiche Jenga (`Time:`), la taille celle de `Salle.exe` en octets.

```text
essai 1 Debug temps=0.53s taille=40998
essai 1 Release temps=0.52s taille=38708
essai 2 Debug temps=0.63s taille=40998
essai 2 Release temps=0.50s taille=38708
essai 3 Debug temps=0.50s taille=40998
essai 3 Release temps=0.52s taille=38708
```

## Les quatre nombres

| | Debug | Release |
| --- | --- | --- |
| Taille de l'exécutable | **40 998 octets** | **38 708 octets** |
| Temps de construction (médiane des 3) | **0,53 s** | **0,52 s** |

## Ce que j'en conclus

- Le Release est plus petit de 2 290 octets (5,6 %) : il ne contient plus les informations de débogage.
- Les temps sont presque égaux, parce que le programme n'a qu'un fichier de trois lignes. L'écart apparaîtra avec le vrai moteur, où l'optimiseur travaille sur des milliers de lignes.
- La toute première construction sur cette machine a pris 3,5 s au lieu de 0,5 s, parce que Jenga sondait alors les compilateurs. Une comparaison faite sur une seule construction aurait donc été faussée.
