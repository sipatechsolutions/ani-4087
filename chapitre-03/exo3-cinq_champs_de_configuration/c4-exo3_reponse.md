# Exercice 3 — Cinq champs de configuration

Le chapitre ne montre que `title`, `width`, `height`, `centered` et `resizable`. `NkWindowConfig` (dans `NKWindow/Core/NkWindowConfig.h`) en a beaucoup d'autres. J'en ai changé cinq, tous dans le même programme :

```cpp
NkWindowConfig cfg;
cfg.title = "La salle";
cfg.width = 1280;  cfg.height = 720;  cfg.centered = true;  cfg.resizable = true;
cfg.minWidth    = 640;          // 1
cfg.maximizable = false;        // 2
cfg.alwaysOnTop = true;         // 3
cfg.opacity     = 0.6f;         // 4
cfg.bgColor     = 0x2060A0FF;   // 5
```

## Comment j'ai observé

Pour chaque champ, je compare la fenêtre configurée à une fenêtre témoin (même programme, sans les cinq lignes). Ce qui se voit, je l'ai regardé. Mais « elle a l'air transparente » ne suffit pas comme preuve. Un script PowerShell lit donc aussi ce que Windows a réellement reçu :
- le style de la fenêtre (`GetWindowLong`) ;
- son style étendu ;
- son opacité (`GetLayeredWindowAttributes`) ;
- la couleur du pixel central d'une capture.

Il essaie aussi de réduire la fenêtre à 300 × 300 avec `SetWindowPos`.

```
[témoin] WS_MAXIMIZEBOX=True   WS_EX_TOPMOST=False  WS_EX_LAYERED=False  alpha=0 (lu=False)
[témoin] capture : 1296x759 px, pixel central R=20 G=20 B=20
[témoin] SetWindowPos 300x300 demande -> obtenu 300x300
[config] WS_MAXIMIZEBOX=False  WS_EX_TOPMOST=True   WS_EX_LAYERED=True   alpha=153 (lu=True)
[config] capture : 1296x759 px, pixel central R=24 G=62 B=101
[config] SetWindowPos 300x300 demande -> obtenu 656x300
```

## Les cinq champs

| # | Ligne | Ce que j'attendais | Ce que j'ai observé |
|---|---|---|---|
| 1 | `cfg.minWidth = 640;` | Impossible de rendre la fenêtre plus étroite que 640 px. | Pour une demande de 300 × 300, Windows donne **656 × 300**. Les 656 px se décomposent en 640 px de zone cliente et 2 × 8 px de bordure. La hauteur, elle, descend bien à 300. La fenêtre témoin accepte 300 × 300 (son minimum par défaut est 160 × 90). |
| 2 | `cfg.maximizable = false;` | Plus de bouton Agrandir. | Le style perd `WS_MAXIMIZEBOX` (True → False). Le bouton reste dessiné dans la barre de titre mais **grisé**, parce que Windows garde la place du bouton Réduire. Le bouton ne disparaît donc pas : il est désactivé. |
| 3 | `cfg.alwaysOnTop = true;` | La fenêtre reste au-dessus des autres. | Le style étendu prend `WS_EX_TOPMOST` (False → True). |
| 4 | `cfg.opacity = 0.6f;` | On voit à travers. | La fenêtre devient « layered » (`WS_EX_LAYERED` = True), avec une **opacité lue de 153/255**, soit exactement 0,6 × 255. Le bureau et les fenêtres derrière sont visibles à travers, barre de titre comprise. |
| 5 | `cfg.bgColor = 0x2060A0FF;` | Un fond bleu (R 32, V 96, B 160) au lieu du gris 0x141414. | Le pixel central vaut **(24, 62, 101)** et non (32, 96, 160). L'écart vient du champ 4 : à 60 % d'opacité, le bleu se mélange à la fenêtre sombre de derrière (environ 12, 12, 12). Vérification : 0,6 × 32 + 0,4 × 12 ≈ 24 ; 0,6 × 96 + 0,4 × 11 ≈ 62 ; 0,6 × 160 + 0,4 × 13 ≈ 101. La fenêtre témoin donne bien (20, 20, 20), soit 0x141414. |

## Ce que j'en retiens

- Les cinq champs aboutissent tous à un réglage Win32 précis : contrainte de taille, bit de style, bit de style étendu, opacité de la fenêtre layered, pinceau de fond. On peut donc vérifier chaque champ sans se fier à son impression.
- Les champs **interagissent**. Lu seul, le champ 5 semblait faux (24, 62, 101 au lieu de 32, 96, 160) ; c'est le champ 4 qui l'expliquait. Pour tester un champ, il vaut mieux le changer seul, ou savoir lesquels se combinent.
- `minWidth` fixe la taille de la **zone cliente**, pas celle de la fenêtre entière. C'est elle qui compte pour le rendu.
