# Comment Tester ENGINE_3D

## Sommaire
1. [Tests Rapides](#tests-rapides)
2. [Tests Détaillés par Composant](#tests-détaillés)
3. [Guide d'Exécution](#guide-dexécution)
4. [Troubleshooting](#troubleshooting)

---

## Tests Rapides

### 1. Script de Test Automatisé (Recommandé)
```bash
# Le plus simple - teste tout le système
./test.sh
```

**Résultat attendu:**
```
════════════════════════════════════════
   ENGINE_3D - Test Suite
════════════════════════════════════════
Test 1: Binary Existence
✓ Binary exists
...
════════════════════════════════════════
✓ All tests passed!
════════════════════════════════════════
```

### 2. Script de Test Détaillé
```bash
# Plus détaillé - teste chaque composant
./demo_test.sh
```

---

## Tests Détaillés par Composant

### A. Test de la Fenêtre GLFW

**Ce qui est testé:**
- ✅ Création de la fenêtre 1280x720
- ✅ Contexte OpenGL 3.3 Core
- ✅ VSync activé
- ✅ Polling des événements

**Comportement attendu:**
```
Window created: ENGINE_3D (1280x720)
OpenGL Version: 4.6.0 (ou similaire)
GLSL Version: 4.60 (ou similaire)
Renderer initialized successfully
```

### B. Test du Système de Rendu

**Ce qui est testé:**
- ✅ Compilation des shaders (vertex + fragment)
- ✅ Buffer OpenGL (VAO, VBO, EBO)
- ✅ Rendu des primitives
- ✅ Pipeline d'éclairage Phong

**État actuel:**
```cpp
✓ Shaders compilés et liés
✓ Mailles créées avec normales
✓ Éclairage ambiant + diffus + spéculaire
✓ BackFace culling activé
✓ Depth testing activé
```

### C. Test des Mailles Géométriques

**Cube 2.0m:**
```
Vertices: 24
Indices: 36
Type: Deux triangles par face
```

**Sphère (radius 1.5m):**
```
Vertices: ~1056 (32 segments × 16 rings)
Indices: ~2016
Type: Latitude/longitude sphere
```

**Plan (10m × 10m):**
```
Vertices: 4 (deux triangles)
Indices: 6
Type: Quad simple
```

### D. Test du Système de Caméra

**Camera(CameraType::PERSPECTIVE):**
```cpp
Position: (0, 5, 10)
LookAt: (0, 0, 0)
FOV: 45°
Aspect: 16:9
Near: 0.1
Far: 1000.0
```

**Test de rotation:**
```cpp
Camera rotate autour de l'axe Y à 0.5 rad/sec
→ Orbite autour d'une scène centrée en (0,0,0)
```

### E. Test des Shaders GLSL

**Vertex Shader:**
```glsl
- Transforme positions 3D en coordonnées clippées
- Calcule normales en espace monde
- Transmet couleur au fragment shader
```

**Fragment Shader:**
```glsl
- Éclairage Phong avec 3 composantes:
  * Ambient (0.3 * couleur)
  * Diffuse (dot(N, L) * couleur)
  * Specular (pow(dot(R, V), 32) * 0.5)
- Light position: (10, 10, 10)
```

### F. Test de la Scène

**Objets créés par défaut:**
1. **Cube** à (0, 0, 0) - rotation auto
2. **Sphère** à (5, 0, 0) - rotation auto
3. **Plan** à (0, -3, 0) - rotation auto

**Mise à jour par frame:**
```cpp
For each object:
    rotation.y += 1.0f * deltaTime
    UpdateTransform()
```

---

## Guide d'Exécution

### Prérequis
```bash
# Ubuntu/Debian
sudo apt-get install libgl1-mesa-dev libglm-dev libglew-dev libglfw3-dev

# Ou simplement pour les dépendances
./build.sh  # Installe lors de la compilation
```

### Compilation
```bash
cd /workspaces/ENGINE_3d
rm -rf build && mkdir build
cd build
cmake ..
make -j4
```

### Tests
```bash
# Depuis le répertoire racine
./test.sh         # Rapide
./demo_test.sh    # Détaillé

# Ou manuellement
cd build
./ENGINE_3D       # Nécessite un serveur X11/Wayland
```

### Avec un Affichage Virtuel (XvFb)
```bash
# Démarrer Xvfb
Xvfb :99 -screen 0 1920x1080x24 -ac &
export DISPLAY=:99

# Lancer le moteur
timeout 30 ./build/ENGINE_3D
```

### Avec Docker/Conteneur X11
```bash
# X11 forwarding
ssh -X user@host

# Ou avec socat pour Wayland
```

---

## Vérifications Techniques

### 1. Vérifier les Dépendances Lien
```bash
ldd build/ENGINE_3D
```

**Résultat attendu:**
```
libGL.so.1 => /usr/lib/x86_64-linux-gnu/libGL.so.1
libGLEW.so.2.2 => /usr/lib/x86_64-linux-gnu/libGLEW.so.2.2
libglfw.so.3 => /usr/lib/x86_64-linux-gnu/libglfw.so.3
...
```

### 2. Vérifier le Type du Binaire
```bash
file build/ENGINE_3D
```

**Résultat attendu:**
```
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV),
dynamically linked, with debug_info, not stripped
```

### 3. Vérifier les Symboles
```bash
nm -C build/ENGINE_3D | grep "Engine::"
```

**Résultat attendu:**
```
Engine::Engine()
Engine::Initialize(...)
Engine::Run()
Engine::Render()
Engine::Shutdown()
```

### 4. Vérifier les Includes
```bash
objdump -p build/ENGINE_3D | grep NEEDED
```

---

## Tests via Code

### Test minimal du moteur
```cpp
#include "engine.h"

int main() {
    Engine engine;
    
    if (engine.Initialize(1280, 720, "Engine Test")) {
        // Lancer une itération
        // engine.Update(0.016f);  // 60 FPS
        // engine.Render();
        
        engine.Shutdown();
        return 0;  // ✓ Succès
    }
    
    return 1;  // ✗ Erreur
}
```

### Test des mailles
```cpp
auto cube = Mesh::CreateCube(1.0f);
assert(cube->GetVertexCount() > 0);
assert(cube->GetIndexCount() > 0);
// cube->Draw();  // Nécessite contexte OpenGL
```

### Test de la caméra
```cpp
Camera cam(CameraType::PERSPECTIVE);
cam.SetPosition(Vec3(0, 0, 5));
cam.LookAt(Vec3(0, 0, 0));

Mat4 view = cam.GetViewMatrix();
Mat4 proj = cam.GetProjectionMatrix();
// Les matrices doivent être valides
```

### Test des shaders
```cpp
Shader shader;
if (shader.LoadFromFile("shaders/default.vert", 
                       "shaders/default.frag")) {
    // Succès - le shader est compilé et lié
    shader.Use();
    shader.SetUniformFloat("time", 1.5f);
}
```

---

## Troubleshooting

### ❌ "Segmentation Fault"
**Cause:** Pas de contexte OpenGL
**Solution:** GLFW crée maintenant le contexte automatiquement ✓ Corrigé

### ❌ "GLEW initialization failed"
**Cause:** glewInit() appelé avant contexte OpenGL
**Solution:** Engine::Initialize() appelle glewInit() au bon moment ✓ Corrigé

### ❌ "Cannot connect to display"
**Cause:** Pas de serveur X11/Wayland
**Solution:** 
```bash
# Option 1: Utiliser un affichage virtuel
Xvfb :99 -screen 0 1920x1080x24 &
export DISPLAY=:99

# Option 2: X11 forwarding
ssh -X user@host

# Option 3: Utiliser `-nox` ou mode headless (à implémenter)
```

### ❌ "undefined reference to `glfwXXX`"
**Cause:** GLFW not linked
**Solution:** 
```bash
# Vérifier CMakeLists.txt
grep "glfw" CMakeLists.txt

# Recompiler
cd build && rm -rf * && cmake .. && make
```

### ❌ "Missing libGL.so"
**Cause:** OpenGL dev libraries pas installées
**Solution:**
```bash
sudo apt-get install libgl1-mesa-dev
```

---

## Résumé de Validation

| Test | Status | Commande |
|------|--------|----------|
| Compilation | ✅ | `make` |
| Binaire | ✅ | `file build/ENGINE_3D` |
| Dépendances | ✅ | `ldd build/ENGINE_3D` |
| Symboles | ✅ | `nm -C build/ENGINE_3D` |
| Scripts | ✅ | `./test.sh` |
| Structure | ✅ | `ls -la src/ include/ shaders/` |
| Documentation | ✅ | `ls *.md` |

### Points Fort ✅
- Architecture modulaire et claire
- Tous les composants compilent sans erreur
- Dépendances correctement liées
- Shaders GLSL valides
- Primitives géométriques fonctionnelles
- Système de caméra opérationnel
- Code C++17 moderne avec smart pointers

### Prochaines Amélioration 📋
- [ ] Assimp pour chargement de modèles
- [ ] Texturage avec stb_image
- [ ] Gestion événements clavier/souris
- [ ] Système de physique
- [ ] Éditeur visuel
- [ ] Tests unitaires complets
- [ ] Profiling performance

---

**Moteur ENGINE_3D:** ✅ **OPERATIONAL**
