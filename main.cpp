#include <vector>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "aquarium.h"
#include "camera.h"
#include "navigationcontrols.h"
#include "object.h"
#include "poisson.h"
#include "renderer.h"
#include "shader.h"
#include "vertexarray.h"

using namespace std;

int main()
{
    /////////////////////////////////// Choix du répertoire du projet //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    string path = "/home/formation/ssaid/opengl/OpenGL-for-3D";
    /////////////////////////Initialisation de GLFW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if(!glfwInit()){
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4); //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //version core

    // Cull triangles which normal is not towards the camera (changer)

    /////////////////////////Ouverture de la fenêtre/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //définition de la taille de la fenêtre
    int width=600;
    int height=600;

    //On récupère les dimensions de l'écran pour créer la fenètre
    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary,nullptr,nullptr, &width, &height);

    //Enfin on crée la fenêtre
    GLFWwindow* window = glfwCreateWindow(width,height,"OpenGL_API",NULL,NULL);
    glfwSwapInterval(1);
    //On vérifie que l'initialisation a bien marché
    if (window==NULL){
        fprintf(stderr, "Erreur lors de la création de la fénêtre\n");
        glfwTerminate();
        return -1;
    }

    //Enfin on définit la fenêtre créée comme la fenêtre sur laquelle on va dessiner
    glfwMakeContextCurrent(window);


    /////////////////////////Initialisation de GLEW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //Initialisation de GLEW
    glewExperimental=true;
    if (glewInit() != GLEW_OK){
        fprintf(stderr, "Erreur lors de l'initialisation de GLEW\n");
        return -1;
    }

    // glEnable(GL_CULL_FACE);

    /////////////////////////On crée un Renderer/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Renderer renderer;

    /////////////////////////On crée un Shader/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Shader shader(path+"/SimpleVertexShader.vsh", path+"/SimpleFragmentShader.fsh");
    shader.Bind();

    /////////////////////////On crée un vertex array/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    VertexArray va;
    va.Bind();

    /////////////////////////On crée la camera et les contrôles/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Camera cam(width, height);
    cam.position = glm::vec3(50,50,150);
    cam.horizontalAngle = 3.15f;
    cam.verticalAngle = 0;

    NavigationControls controls(window, &cam);

    /////////////////////////Création des formes à afficher/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Aquarium aquarium(25, glm::vec3(100,55,50));

    Object murs(Aquarium::get_murs(), Aquarium::get_uvb_murs(), path+"/ressources/texture_bois.png");
    Object eau(Aquarium::get_eau(), Aquarium::get_uvb_eau(), path +"/ressources/eau.jpg");

    /////////////// Poissons //////////////////////

    vector<Object*> poissons_obj;
    for (int i=0; i<25; i++){
        poissons_obj.push_back(new Object(Poisson::get_vb_poisson(), Poisson::get_uvb_poisson(), path +"/ressources/texture_poisson.png"));
    }

    /////////////////////////Création de la matrice MVP/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    cam.computeMatrices(width, height);
    glm::mat4 v = cam.getViewMatrix();
    glm::mat4 p = cam.getProjectionMatrix();
    glm::mat4 vp = p*v;

    shader.setUniformMat4f("MVP", vp);


    /////////////////////////Boucle de rendu/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    // Assure que l'on peut capturer les touche de clavier
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    //On indique la couleur de fond
    glClearColor(0.0f, 0.0f, 0.2f, 0.0f);

    //On autorise les tests de profondeur

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthFunc(GL_LESS);

    float lastTime = glfwGetTime();
    float currentTime, deltaTime;

    /////////// Générateur de nombres aléatoires à chaque lancement du programme pour le suivi des poissons ///////////

    srand(time(nullptr));
    int rand_num_poisson = std::rand() %25 ;
    /////////// Création du choix des deux modes de contrôles ///////////
    bool mode_suivi = false;
    bool ctrl_enfonce = false;


    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){

        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;

        aquarium.update();

        vector<Poisson> liste_poissons=aquarium.get_poissons();
        if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS && !ctrl_enfonce){
            mode_suivi = !mode_suivi;
        }
        ctrl_enfonce = (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS);

        for (int i=0; i<25; i++){
            poissons_obj[i]->position = liste_poissons[i].get_position();
            glm::vec3 vitP = liste_poissons[i].get_vitesse();
            poissons_obj[i]->rotationAngles.y = atan2(vitP.x, vitP.z);
        }

        ///////// Switch entre les deux modes de contrôle possibles /////////

        if(mode_suivi){
            cam.position = liste_poissons[rand_num_poisson].get_position();
            glm::vec3 vitC = liste_poissons[rand_num_poisson].get_vitesse();
            cam.horizontalAngle = atan2(vitC.x, vitC.z);
            cam.verticalAngle = asin(vitC.y);
        }
        controls.update(deltaTime, &shader);

        cam.computeMatrices(width, height);

        v = cam.getViewMatrix();
        p = cam.getProjectionMatrix();

        vp = p*v;

        ////////////////On commence par vider les buffers///////////////

        renderer.Clear();
        shader.setUniform1f("alpha", 1.0f);
        murs.SetMVP(vp, shader);
        renderer.Draw(va, murs, shader);

        for (int i=0; i<25; i++){
            shader.setUniform1f("alpha", 1.0f);
            poissons_obj[i]->SetMVP(vp, shader);
            renderer.Draw(va, *poissons_obj[i], shader);
        }

        shader.setUniform1f("alpha", 0.5f);
        eau.SetMVP(vp, shader);
        renderer.Draw(va, eau, shader);

        ////////////////Partie rafraichissement de l'image et des évènements///////////////
        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();
    }
    for (int i=0; i<25; i++) delete poissons_obj[i];

    glfwTerminate();

    return 0;
}
