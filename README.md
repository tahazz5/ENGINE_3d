# ENGINE_3D - C++ 3D Graphics Engine

Un moteur 3D complet en C++ avec OpenGL, GLM et une architecture modulaire.

## Structure du Projet

```
ENGINE_3D/
├── src/                 # Fichiers source (.cpp)
│   ├── main.cpp         # Point d'entrée
│   ├── engine.cpp       # Boucle principale
│   ├── window.cpp       # Gestion de la fenêtre
│   ├── renderer.cpp     # Système de rendu
│   ├── shader.cpp       # Gestion des shaders
│   ├── mesh.cpp         # Données géométriques
│   ├── camera.cpp       # Caméra 3D
│   └── scene.cpp        # Gestion de la scène
├── include/             # Fichiers headers (.h)
│   ├── engine.h
│   ├── window.h
│   ├── renderer.h
│   ├── shader.h
│   ├── mesh.h
│   ├── camera.h
│   ├── scene.h
│   └── math_types.h
├── shaders/             # Shaders GLSL
│   ├── default.vert
│   └── default.frag
├── assets/              # Ressources (textures, modèles, etc.)
├── build/               # Répertoire de compilation
├── CMakeLists.txt       # Configuration CMake
└── README.md            # Ce fichier
```

## Composants Principaux

### Engine
- Boucle principale avec gestion du temps
- Initialisation et fermeture du système
- Coordination entre les systèmes

### Renderer
- Pipeline de rendu OpenGL
- Gestion des shaders
- Rendu des mailles

### Scene
- Gestionnaire d'objets
- Caméra
- Boucle de mise à jour

### Mesh
- Représentation géométrique
- Générateurs primitives (cube, sphère, plan)
- Calcul des normales

### Camera
- Projection perspective et orthographique
- Mouvements et rotation
- Matrice de vue

### Shader
- Chargement et compilation GLSL
- Gestion des uniforms
- Liaison de programme

### Window
- Création de fenêtre
- Événements (structure de base)

## Dépendances

- **OpenGL**: Rendu graphique
- **GLM**: Mathématiques 3D (matrices, vecteurs, quaternions)
- **Standard Library**: Conteneurs et utilitaires

## Compilation

### Prérequis
- C++17 ou plus récent
- CMake 3.10+
- OpenGL dev libraries
- GLM library

### Sur Linux/macOS
```bash
mkdir build
cd build
cmake ..
make
```

### Sur Windows
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Utilisation

### Exemple basique

```cpp
Engine engine;
if (!engine.Initialize(1280, 720, "My 3D App")) {
    return 1;
}
engine.Run();
```

### Ajouter un objet à la scène

```cpp
auto mesh = Mesh::CreateCube(2.0f);
auto objectPtr = scene->AddObject(mesh);
objectPtr->position = Vec3(0, 2, 0);
objectPtr->UpdateTransform();
```

### Créer un shader personnalisé

```cpp
Shader customShader;
customShader.LoadFromFile("vertexPath.vert", "fragmentPath.frag");
renderer->DrawMesh(mesh, transform, &customShader);
```

## Fonctionnalités

✓ Rendu 3D avec OpenGL 3.3+
✓ Pipeline d'éclairage
✓ Système de caméra
✓ Générateurs de primitives
✓ Gestion des shaders
✓ Système de scène
✓ Architecture orientée objet

## Extensions Futures

- [ ] Chargement de modèles (Assimp)
- [ ] Système de textures
- [ ] Système de particules
- [ ] Physique 3D (Bullet)
- [ ] Éclairage avancé (PBR)
- [ ] Ombres dynamiques
- [ ] Post-processing
- [ ] Éditeur intégré
- [ ] Système de sons
- [ ] Scripting (Lua/Python)

## Performance

- Batch rendering pour optimiser les appels GPU
- Frustum culling pour réduire les calculs inutiles
- Overhead minimal de la gestion de scène

## Notes de Développement

- Utilise GLM pour les mathématiques 3D
- Architecture modulaire et extensible
- Gestion de mémoire avec smart pointers
- Séparation claire entre interface et implémentation

## Licence

MIT License - Libre d'utilisation et de modification