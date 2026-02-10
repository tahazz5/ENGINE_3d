// Exemple d'utilisation du moteur ENGINE_3D
// Ce fichier montre comment créer une scene complète

#include "engine.h"
#include "renderer.h"
#include "scene.h"
#include "camera.h"
#include "mesh.h"
#include "shader.h"

// Exemple 1: Créer et initialiser l'engine
void example_basic_engine() {
    Engine engine;
    
    // Initialiser avec dimensions et titre
    if (!engine.Initialize(1280, 720, "ENGINE_3D - Example")) {
        // Quitter si init échoue
        return;
    }
    
    // Lancer la boucle principale
    engine.Run();
}

// Exemple 2: Créer une scène personnalisée
void example_custom_scene() {
    Engine engine;
    engine.Initialize(1280, 720, "Custom Scene");
    
    // Récupérer la scène depuis l'engine
    // Scene* scene = engine.GetScene();
    
    // Créer plusieurs objets
    // auto cube = Mesh::CreateCube(1.0f);
    // auto sphere = Mesh::CreateSphere(0.5f, 32, 16);
    // auto plane = Mesh::CreatePlane(10.0f, 10.0f);
    
    // auto cubeObj = scene->AddObject(cube);
    // cubeObj->position = Vec3(-3, 0, 0);
    
    // auto sphereObj = scene->AddObject(sphere);
    // sphereObj->position = Vec3(0, 0, 0);
    
    // auto planeObj = scene->AddObject(plane);
    // planeObj->position = Vec3(0, -2, 0);
    
    // engine.Run();
}

// Exemple 3: Utiliser des shaders personnalisés
void example_custom_shader() {
    // Créer un shader personnalisé
    // Shader customShader;
    // customShader.LoadFromFile("shaders/custom.vert", "shaders/custom.frag");
    
    // Utiliser dans le rendu
    // renderer->DrawMesh(mesh, transform, &customShader);
}

// Exemple 4: Contrôler la caméra
void example_camera_control() {
    Engine engine;
    engine.Initialize(1280, 720, "Camera Control");
    
    // Scene* scene = engine.GetScene();
    // Camera* camera = scene->GetCamera();
    
    // Définir les paramètres de la caméra
    // camera->SetPosition(Vec3(0, 5, 10));
    // camera->LookAt(Vec3(0, 0, 0));
    
    // Perspective personnalisée
    // camera->SetPerspective(60.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
    
    // engine.Run();
}

// Exemple 5: Dynamique des objets
void example_dynamic_objects() {
    Engine engine;
    engine.Initialize(1280, 720, "Dynamic Objects");
    
    // Créer des objets uniquement
    // Scene* scene = engine.GetScene();
    
    // while (engine.IsRunning()) {
    //     // Créer un nouvel objet toutes les 2 secondes
    //     static float spawnTimer = 0;
    //     // spawnTimer += deltaTime;
    //     // if (spawnTimer >= 2.0f) {
    //     //     auto mesh = Mesh::CreateSphere(0.5f);
    //     //     auto obj = scene->AddObject(mesh);
    //     //     spawnTimer = 0;
    //     // }
    // }
}

// Les fonctions commentées ci-dessus nécessitent que l'Engine expose
// certaines méthodes publiques (GetScene(), GetRenderer(), etc)
// Ces peuvent être facilement ajoutées selon vos besoins.

int main() {
    // Exécuter l'exemple basique
    example_basic_engine();
    
    return 0;
}
