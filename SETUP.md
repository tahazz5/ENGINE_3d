# Fichier de configuration pour le projet ENGINE_3D

## Installation des dépendances

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libglm-dev \
    libgl1-mesa-dev \
    libx11-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev
```

### Fedora/RHEL
```bash
sudo dnf install -y \
    gcc-c++ \
    cmake \
    git \
    glm-devel \
    mesa-libGL-devel \
    libX11-devel
```

### macOS
```bash
brew install cmake glm

# Or via MacPorts:
sudo port install cmake +universal
sudo port install glm +universal
```

### Windows (avec vcpkg)
```bash
vcpkg install glm:x64-windows
vcpkg install opengl:x64-windows
```

## Configuration du Projet

1. **Cloner le repository**
```bash
git clone <repository-url>
cd ENGINE_3d
```

2. **Compiler le projet**
```bash
chmod +x build.sh
./build.sh
```

3. **Exécuter l'application**
```bash
./build/ENGINE_3D
```

## Configuration IDE

### VS Code
1. Installer l'extension "C/C++" de Microsoft
2. CMake Tools extension
3. Les fichiers de configuration sont dans `.vscode/`

### CLion
1. Ouvrir le projet
2. CLion détectera automatiquement CMakeLists.txt
3. Build > Build Project

### Visual Studio
1. Installer "Desktop development with C++"
2. Ouvrir le dossier du projet
3. CMake se configure automatiquement

## Architecture Modulaire

Le moteur est construit avec une architecture modulaire permettant:

- **Ajout facile de nouvelles classes**: Ajouter header dans `include/` et source dans `src/`
- **Système de plugins**: Structure prête pour l'extension
- **Tests unitaires**: Prêt pour intégration de tests
- **Documentation**: Chaque module est bien documenté

## Prochaines Étapes

1. Implémenter le rendu réel avec GLFW/SDL
2. Ajouter le chargement de textures
3. Intégrer Assimp pour les modèles 3D
4. Ajouter un système de physique
5. Créer un éditeur visuel

## Troubleshooting

### CMake ne trouve pas GLM
```bash
# Installer GLM
sudo apt-get install libglm-dev

# Ou modifier CMakeLists.txt avec le chemin custom
set(GLM_INCLUDE_DIR "/usr/include/glm")
```

### Erreurs de linking OpenGL
```bash
# S'assurer que les libs OpenGL sont installées
sudo apt-get install libgl1-mesa-dev
```

### Build obsolète
```bash
rm -rf build
mkdir build
cd build
cmake ..
make
```
