# Simulateur d'avion en C++ avec OpenGL

Ce projet est un simulateur d'avion en 3D réalisé dans le cadre d'un TP. Un avion (modèle OBJ texturé) survole une Terre représentée par un grand plan texturé d'une carte du monde, éclairé par un Soleil qui tourne autour du plan. L'avion se pilote au clavier, la caméra le suit et peut orbiter autour de lui.

Le projet est construit à partir du code de base fourni pour le corrigé du TP de Florian Geniet : l'architecture d'origine a été conservée et complétée.

<img src="images/capture_pilotage.png" alt="Vue de pilotage" width="300">
<img src="images/Capture_Avion.png" alt="Vue de profil" width="300">

# Commandes

Les touches sont celles du clavier (Azerty pour les lettres, sinon les flèches pour les autres types de clavier)

| Touche | Action |
|---|---|
| `Z` ou `↑` | Augmenter la vitesse (maximum : 30 unités/s) |
| `S` ou `↓` | Diminuer la vitesse (minimum : 3 unités/s, l'avion ne s'arrête jamais) |
| `Q` ou `←` | Rotation vers la gauche |
| `D` ou `→` | Rotation vers la droite |
| `Espace` | Rotation vers le haut (nez levé, limité à environ +34°) |
| `Shift` | Rotation vers le bas (nez baissé, limité à environ −34°) |
| Clic gauche **maintenu** + souris (ou pavé tactile) | Orbiter la caméra autour de l'avion |
| Molette enfoncée + souris | Orbiter la caméra autour de l'avion |
| `Échap` | Quitter |

## Technologies utilisés

- **C++** (standard défini dans `CMakeLists.txt`)
- **OpenGL 3.3** et shaders **GLSL**
- **GLFW** : fenêtre, clavier, souris
- **GLEW** : chargement des fonctions OpenGL
- **GLM** : vecteurs et matrices
- **stb_image** : chargement des textures
- **Dear ImGui** : interface de débogage du mode navigation
- **CMake** et **Qt Creator** comme environnement de développement

## Installation et compilation

Le projet a été développé sous Windows avec **MSYS2 (UCRT64)**, CMake et Qt Creator.

### 1. Récupérer le projet

```bash
git clone https://github.com/nolvidesmandomboy/Nolvides_Mandomboy_Sujet_2.git
```

### 2. Adapter le chemin du projet 

Le chemin des ressources (shaders, textures, modèles) est écrit en dur au début de `main.cpp`. Il faut le modifier pour qu'il corresponde à l'emplacement du projet sur la machine utilisée :

```cpp
string path = "C:/Users/dell/Simulateur_d_Avion";   // chemin à supprimer et à remplacer par le chemin où se trouve le projet cloné
```

### 4. Compiler et lancer
Avant d'ouvrir le projet, il faut supprimer le dossier `Build`
- **Avec Qt Creator** : ouvrir `CMakeLists.txt`, choisir le kit MSYS2 UCRT64, puis construire et exécuter.
- **En ligne de commande** :

```bash
cd Simulateur_d_Avion
cmake -S . -B build -G Ninja
cmake --build build
./build/Simulateur_d_Avion
```

## Limites connues

- Pas d'ombres projetées : une face non éclairée n'a que la lumière ambiante.
- Une seule texture par objet : le modèle de l'avion possède plusieurs matériaux dans son fichier d'origine, qui ne sont pas lus.
- Le plan de la Terre est fini (200 × 200) : l'avion peut en sortir.
- Le Soleil est une source de lumière invisible (aucun objet n'est dessiné).

## Crédits

- Code de base du TP : `OpenGL_API_V9` de Florian Geniet [lien du projet Gitlab](https://gitlab.com/fgeniet/opengl_tp/-/tree/main/corrig%C3%A9/OpenGL_API_V9?ref_type=heads).
- Bibliothèques : [GLFW](https://www.glfw.org/), [GLEW](https://glew.sourceforge.net/), [GLM](https://github.com/g-truc/glm), [stb_image](https://github.com/nothings/stb), [Dear ImGui](https://github.com/ocornut/imgui).
- Source du Fichier Obj de l'avion : [Turbosquid](https://www.turbosquid.com/fr/3d-models/boeing-737-airplane-3d-model-2231443)
- Auteur : Nolvides Mandomboy (GitHub : [nolvidesmandomboy](https://github.com/nolvidesmandomboy)) assisté de l'IA Claude.
