# Chapitre 3 — Exercice 11 : le fichier de projet lu en entier

Fichier lu : `Applications/NKXRDemo/NKXRDemo.jenga`, 77 lignes, commentaires compris.

## Ce qu'il construit

Une application à fenêtre (`windowedapp()`) en C++17 : **NKXRDemo**. D'après le commentaire d'en-tête, elle affiche une scène du moteur en **stéréo simulée** : le module NKXR, avec son simulateur de bureau (la souris joue la tête, ZQSD ou WASD pour se déplacer), dessine les deux yeux côte à côte. Un renderer « compositeur » possède l'image finale, et un renderer par œil dessine hors écran.

Trois variables d'environnement servent aux essais automatiques : `NK_XR_SIM_POSE` (pose figée), `NK_XR_SHOT` (captures par œil) et `NK_XR_EXIT` (quitter au bout d'un temps). Les sources sont `src/**.cpp`, et les sorties vont dans `Build/Obj` et `Build/Bin`, rangées par configuration, système et projet.

## Ce dont il dépend

Des 23 modules de `nkentseudependson` : NKXR, NKRenderer, NKRHI, NKSL, NKGLSlang, NKSPIRVCross, NKSerialization, NKReflection, NKFileSystem, NKFont, NKImage, NKGlad, NKEvent, NKWindow, NKMath, NKTime, NKLogger, NKStream, NKContainers, NKMemory, NKCore, NKPlatform, NKThreading. Il ajoute deux dossiers d'en-têtes : `src`, et les en-têtes Vulkan 1.4.350 de `Externals`.

## Ce qui change d'un système à l'autre

| Système | Toolchain | Définitions | Bibliothèques |
| --- | --- | --- | --- |
| Windows (hors UWP et Xbox) | `TC_WINDOWS` | `WIN32_LEAN_AND_MEAN`, `_UNICODE`, `UNICODE` | user32, gdi32, opengl32, dwmapi, shell32, advapi32, d3d11, d3d12, dxgi, dxguid, d3dcompiler, uuid, ole32 |
| Linux, fenêtres X11 (le défaut) | `clang-native` | `NKENTSEU_FORCE_WINDOWING_XLIB_ONLY` | pthread, X11, Xext, GL |
| macOS | `clang-native` | aucune | frameworks Cocoa, QuartzCore, OpenGL |

Debug et Release ont aussi leurs filtres. En Debug : `_DEBUG` et `DEBUG`, aucune optimisation, symboles de débogage. En Release : `NDEBUG`, optimisation pour la vitesse, aucun symbole.

## Les trois pièges documentés, et ce qui se passerait sans la ligne

1. **NKGLSlang et NKSPIRVCross nommés explicitement** dans les dépendances. Le commentaire dit que le lieur d'un exécutable qui tire NKSL et NKRHI ne les récupère pas de façon transitive. *Sans ces deux noms* : tout compilerait, puis l'édition de liens échouerait sur des dizaines de `undefined reference` vers des fonctions de glslang et de SPIRV-Cross. J'ai reproduit ce piège en petit à l'exercice 4.
2. **`defines(["NK_RHI_VK_ENABLED"])`**. C'est un define local de NKRHI, qui n'est pas propagé aux projets qui l'utilisent. *Sans cette ligne* : `NkVulkanDevice.h` montrerait à la démo sa classe « stub », une coquille vide, et le code de liaison OpenXR, qui utilise le vrai périphérique Vulkan, ne compilerait pas. C'est le piège des exercices 5 et de la démonstration 3.
3. **`advapi32` dans les bibliothèques Windows**. Le commentaire explique que `RegGetValueA` sert à trouver dans le registre le runtime OpenXR actif (backend OpenXR, étape 2a). *Sans cette bibliothèque* : la compilation passerait, mais l'édition de liens échouerait sur `undefined reference to RegGetValueA`, sans que rien dans le message ne dise qu'il manque `advapi32`.

Le chemin vers les en-têtes Vulkan est un quatrième piège, plus discret : `NkVulkanDevice.h` inclut `vulkan.h`. Sans ce chemin, on obtiendrait `vulkan/vulkan.h: file not found` dans un fichier que la démo n'inclut même pas directement.
