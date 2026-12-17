# Exercice 4 — Fermer proprement

## Le code

Le programme complet est dans [`fermer.cpp`](fermer.cpp). Il est construit par Jenga comme projet `SalleFermer`, avec le même `.jenga` que l'exercice 1. En voici le cœur :

```cpp
bool running = true;              // LE seul interrupteur de la boucle
const char *raison = "?";
NkEventSystem &events = NkEvents();
events.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
    running = false;
    raison = "croix";
});
events.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e) {
    if (e->GetKey() == NkKey::NK_ESCAPE) {
        running = false;
        raison = "echap";
    }
});

long images = 0;
while (running) {
    events.PollEvents();
    ++images;
    NkClock::Sleep((int64)10);
}

// L'endroit unique où l'on arrive, quelle que soit la sortie.
window.Close();
/* ... on écrit "sortie par <raison> après <n> images" dans sortie_fermer.txt ... */
return 0;
```

## L'essai

Un script lance le programme deux fois :
- la première fois, il envoie `WM_CLOSE` à la fenêtre (c'est le message que produit un clic sur la croix) ;
- la seconde fois, il appuie sur Échap.

```
croix : termine=True en 183 ms, code 0
echap : termine=True en 116 ms, code 0
```

`sortie_fermer.txt` après les deux essais :

```
sortie par croix apres 131 images
sortie par echap apres 121 images
```

Les deux sorties se terminent en moins de 200 ms, avec le code 0, et laissent la **même trace écrite par le même code**.

## Pourquoi la croix a besoin d'un callback

Avec le programme de quinze lignes (exercice 1), un clic sur la croix **ne ferme pas la fenêtre** : après le `WM_CLOSE`, le processus tournait encore 10 s plus tard. La raison est dans `NkWin32EventSystem.cpp` : à la réception de `WM_CLOSE`, le moteur se contente de mettre un `NkWindowCloseEvent` dans la file (`suppressDefaultProc = true`). Il n'appelle pas `DestroyWindow`. La croix *demande* la fermeture, et c'est l'application qui décide. Si personne n'écoute cet événement, la demande est perdue.

## Pourquoi les deux sorties doivent aboutir au même endroit

Fermer une application, ce n'est pas seulement sortir de la boucle. C'est aussi tout ce qui suit la boucle :
- détruire la fenêtre (`window.Close()`) ;
- écrire le journal et fermer les fichiers ;
- plus tard, libérer le GPU et arrêter la session XR (`xrEndSession`, `xrDestroySession`), sauvegarder.

Si chaque sortie avait son propre chemin, ce nettoyage devrait être écrit deux fois. Par exemple, Échap ferait un `return` ou un `exit()` directement depuis son callback. Un jour, l'un des deux chemins oublierait une étape, et ce serait celui qu'on teste le moins. Ici, les deux callbacks ne font que **baisser le même drapeau**. La boucle termine proprement son tour en cours (on ne quitte pas au milieu d'une image), puis l'exécution arrive à l'unique bloc de nettoyage. La preuve est dans le fichier : la croix et Échap ont écrit la même ligne, au même endroit du code.

Le drapeau a un autre avantage : il est levé **depuis un callback**, donc pendant `PollEvents()`. Si Échap appelait `exit()` à cet endroit, on quitterait depuis le milieu du système d'événements, avec la fenêtre encore enregistrée. Un booléen lu en haut de la boucle repousse la décision à un moment sûr.
