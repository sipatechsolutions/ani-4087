# Chapitre 3 — Exercice 7 : les vingt-trois, triées

J'ai pris la liste dans `Applications/NKXRDemo/NKXRDemo.jenga` (l'appel à `nkentseudependson`) : NKXR, NKRenderer, NKRHI, NKSL, NKGLSlang, NKSPIRVCross, NKSerialization, NKReflection, NKFileSystem, NKFont, NKImage, NKGlad, NKEvent, NKWindow, NKMath, NKTime, NKLogger, NKStream, NKContainers, NKMemory, NKCore, NKPlatform, NKThreading. J'en compte bien 23.

## Groupe 1 : le nom suffit à deviner le rôle (12)

| Module | Rôle deviné |
| --- | --- |
| NKMath | vecteurs, matrices, quaternions |
| NKTime | horloge, durées, temps d'image |
| NKLogger | écrire des messages de journal |
| NKFileSystem | lire et écrire des fichiers, chemins |
| NKFont | charger des polices et dessiner du texte |
| NKImage | charger des images (textures) |
| NKWindow | ouvrir une fenêtre |
| NKEvent | clavier, souris, événements de la fenêtre |
| NKMemory | allocateurs de mémoire |
| NKContainers | tableaux, listes et tables propres au moteur |
| NKThreading | fils d'exécution, verrous |
| NKRenderer | dessiner la scène |

## Groupe 2 : une idée, sans certitude (8)

| Module | Mon idée |
| --- | --- |
| NKXR | le module de réalité virtuelle (casque, OpenXR, simulateur) |
| NKRHI | « Rendering Hardware Interface » : une couche commune au-dessus de Vulkan, Direct3D et OpenGL |
| NKCore | les types et macros de base que tout le monde inclut |
| NKPlatform | ce qui change d'un système à l'autre |
| NKStream | des flux de lecture et d'écriture d'octets |
| NKSerialization | enregistrer un objet dans un fichier et le relire |
| NKReflection | décrire les types pendant l'exécution (noms des champs) |
| NKGlad | « GL » m'évoque OpenGL, sans plus |

## Groupe 3 : je n'en savais rien (3)

J'ai ouvert l'en-tête principal de chacun. Une phrase par module :

- **NKSL** (`Kernel/Runtime/NKSL/src/NKSL/NKSL.h`) : c'est le « Nkentseu Shader Language », le compilateur de shaders du moteur. Il traduit les shaders vers SPIR-V et les autres langages, et ne dépend que des modules de base, sans connaître NKRHI.
- **NKGLSlang** (`Externals/Libs/NKGLSlang`, en-tête `glslang/Public/ShaderLang.h`) : c'est glslang, de Khronos, empaqueté pour Jenga. Il compile du GLSL en SPIR-V, et NKSL s'en sert.
- **NKSPIRVCross** (`Externals/Libs/NKSPIRVCross`, voir `NOTICE_NKENTSEU.md`) : c'est SPIRV-Cross, de Khronos, empaqueté pour Jenga. Il retraduit du SPIR-V en GLSL, HLSL ou MSL pour les autres API graphiques.

Le README de NKGlad confirme aussi mon idée du groupe 2 : c'est glad, le chargeur des fonctions OpenGL.
