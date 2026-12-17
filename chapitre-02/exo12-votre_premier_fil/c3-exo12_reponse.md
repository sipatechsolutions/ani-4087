# Chapitre 3 — Exercice 12 : votre premier fil

Voici mon fichier de projet pour tout le cours. Les lignes `# [ ]` seront cochées (`# [x]`) au fur et à mesure. Quand je ne connais pas encore le contenu d'un chapitre, je l'écris, et je compléterai sa ligne en l'ouvrant.

```python
from Jenga import *

with workspace("Salle"):
    configurations(["Debug", "Release"])
    targetoses([TargetOS.WINDOWS, TargetOS.LINUX, TargetOS.ANDROID])
    targetarchs([TargetArch.X86_64, TargetArch.ARM64])

    with project("Salle"):
        windowedapp()
        language("C++")
        cppdialect("C++17")
        files(["src/**.cpp"])
        includedirs(["src"])

        with filter("config:Debug"):
            defines(["_DEBUG"])
            optimize("Off")
            symbols(True)
        with filter("config:Release"):
            defines(["NDEBUG"])
            optimize("Speed")
            symbols(False)

        # --- Le fil du cours : une ligne par chapitre ---------------------------
        # [x] Ch. 1  Le corps et la machine : mesurer le temps d'image (NKTime), viser 11 ms.
        # [x] Ch. 2  Poses et espaces : NKMath (vecteurs, quaternions, matrices).
        # [x] Ch. 3  Jenga : ce fichier, Debug et Release, filtres Windows, Linux, Android.
        # [ ] Ch. 4  Ouvrir une fenetre : NKWindow, NKEvent, NKPlatform (+ user32, gdi32 / X11).
        # [ ] Ch. 5  Dessiner : NKRHI, NKRenderer, NKGlad (+ opengl32 / GL).
        # [ ] Ch. 6  Les shaders : NKSL, avec NKGLSlang et NKSPIRVCross nommes explicitement.
        # [ ] Ch. 7  Les ressources : NKImage, NKFont, NKFileSystem, lues par le systeme de fichiers du moteur.
        # [ ] Ch. 8  Les chaines d'echange : une cible hors ecran par oeil.
        # [ ] Ch. 9  a preciser a l'ouverture du chapitre.
        # [ ] Ch. 10 a preciser a l'ouverture du chapitre.
        # [ ] Ch. 11 a preciser a l'ouverture du chapitre.
        # [ ] Ch. 12 Les actions : NKXR, usages, poses de la main, vibration.
        # [ ] Ch. 13 a preciser a l'ouverture du chapitre.
        # [ ] Ch. 14 Le vrai backend OpenXR : en-tetes Vulkan, NK_RHI_VK_ENABLED, advapi32.
        # [ ] Ch. 15 Le backend, suite : chargement du runtime, ordre de destruction.
        # [ ] Ch. 16 Mesurer avant d'optimiser : profils en Release seulement.
        # [ ] Ch. 17 Se deplacer sans nausee : decalage de monde, vignettage.
        # [ ] Ch. 18 Panneaux lisibles et son spatial : ancrages, auditeur, occlusion.
        # [ ] Ch. 19 a preciser a l'ouverture du chapitre.
        # [ ] Ch. 20 a preciser a l'ouverture du chapitre.
        # [ ] Ch. 21 a preciser a l'ouverture du chapitre.
        # [ ] Ch. 22 Relire le journal de bord du portage (exercice 24 de ce chapitre).

        with filter("system:Windows"):
            defines(["WIN32_LEAN_AND_MEAN"])
            # [ ] Ch. 4 : links(["user32", "gdi32"])
            # [ ] Ch. 5 : links(["opengl32"])

        with filter("system:Linux"):
            pass
            # [ ] Ch. 4 : links(["pthread", "X11"])
            # [ ] Ch. 5 : links(["GL"])

        with filter("system:Android"):
            pass
            # [ ] Paquet et signature : application Android, cle de signature hors depot.
            # [ ] links(["android", "log", "EGL", "GLESv3"])
```
