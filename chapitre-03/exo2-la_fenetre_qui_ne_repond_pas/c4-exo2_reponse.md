# Exercice 2 — La fenêtre qui ne répond pas

## Le changement

Le programme de quinze lignes de l'exercice 1, avec une seule ligne retirée : `NkEvents().PollEvents();`. La boucle tourne toujours. Elle dort 10 ms par tour et ne dépile plus aucun message.

```cpp
while (window.IsOpen()) {
    // NkEvents().PollEvents();   <- retiré
    NkClock::Sleep((int64)10);
}
```

(Pour pouvoir chronométrer, je l'ai lancé dans mon banc d'essais, mode `bloque` : c'est la même boucle, avec en plus une durée maximale de 40 s pour que le programme s'arrête seul.)

## Comment j'ai chronométré

Je ne voulais pas mesurer « à l'œil » le moment où le titre change. Un script PowerShell lance le programme, retrouve la fenêtre (classe `NkApp`, titre « La salle ») et interroge `IsHungAppWindow` toutes les 100 ms. Cette fonction Win32 répond `vrai` quand Windows considère la fenêtre comme bloquée. Au premier `vrai`, le script clique au milieu de la fenêtre, attend 2,5 s et capture la fenêtre qui est alors au premier plan.

## Résultat

```
t=  0.1 s  IsHungAppWindow=False
t=  1.1 s  IsHungAppWindow=False
t=  2.3 s  IsHungAppWindow=False
t=  3.4 s  IsHungAppWindow=False
t=  4.5 s  IsHungAppWindow=False
DECLAREE BLOQUEE a t = 4.99 s apres l'apparition
fenetre au premier plan apres le clic : titre 'La salle (Ne répond pas)'
t=  9.0 s  IsHungAppWindow=True
...
t= 34.0 s  IsHungAppWindow=True
fin du processus (code 0) a t = 40.2 s
```

**Windows déclare la fenêtre bloquée au bout de 4,99 s, soit 5 secondes.**

![La fenêtre déclarée bloquée](exo2_ne_repond_pas.png)

La capture montre ce qui apparaît après le clic. Windows a remplacé la fenêtre par sa « fenêtre fantôme ». Le titre est devenu **« La salle (Ne répond pas) »**, et le contenu est le dernier dessin connu (le fond 0x141414 par défaut).

## Ce que ça montre

- **Le programme n'est pas planté, il est sourd.** Le journal du mode `bloque` se termine par `sortie par : duree, apres 3761 images, 40011.0 ms`. La boucle a donc fait 3 761 tours en 40 s (environ 94 par seconde, ce qu'on attend d'un `Sleep(10)`), et le processus est sorti normalement (code 0). Pour Windows, peu importe que la boucle tourne : ce qui compte, c'est que personne ne vient chercher les messages de la fenêtre.
- **Le seuil de 5 s est celui de Windows, pas celui du moteur.** La fenêtre passe « bloquée » quand le fil qui l'a créée n'a lu aucun message depuis 5 secondes. Jusqu'à 4,5 s, rien ne se voit.
- **Conséquence pour une application VR :** un chargement de 6 s fait sur le fil de la fenêtre, sans `PollEvents`, suffit à faire griser la fenêtre et à proposer à l'utilisateur de « fermer le programme ». Il faut dépiler les événements à chaque tour, même pendant un chargement.
