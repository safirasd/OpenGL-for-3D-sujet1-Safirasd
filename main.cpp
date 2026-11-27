#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include <vector>

#include "vertexbuffer.h"
#include "vertexarray.h"
#include "shader.h"
#include "renderer.h"
#include "camera.h"
#include "navigationcontrols.h"
#include "aquarium.h"
#include "object.h"

using namespace std;

int main()
{
    string path = "/home/said/opengl/tp1safira/tp1";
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

    glEnable(GL_CULL_FACE);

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

    Aquarium aquarium(25, glm::vec3(100,60,50));

    vector<glm::vec3> faces = {
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 50.0f),
        glm::vec3(100.0f, 0.0f, 50.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(100.0f, 0.0f, 50.0f),
        glm::vec3(100.0f, 0.0f, 0.0f),

        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(100.0f, 0.0f, 0.0f),
        glm::vec3(100.0f, 60.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(100.0f, 60.0f, 0.0f),
        glm::vec3(0.0f, 60.0f, 0.0f),

        glm::vec3(0.0f, 0.0f, 50.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 60.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 50.0f),
        glm::vec3(0.0f, 60.0f, 0.0f),
        glm::vec3(0.0f, 60.0f, 50.0f),

        glm::vec3(100.0f, 60.0f, 0.0f),
        glm::vec3(100.0f, 0.0f, 50.0f),
        glm::vec3(100.0f, 60.0f, 50.0f),
        glm::vec3(100.0f, 0.0f, 0.0f),
        glm::vec3(100.0f, 0.0f, 50.0f),
        glm::vec3(100.0f, 60.0f, 0.0f)
    };

    vector<glm::vec2> uv_buffer_murs = {
        glm::vec2(0,0), glm::vec2(0,1),glm::vec2(1,1), glm::vec2(0,0), glm::vec2(1,1), glm::vec2(1,0),
        glm::vec2(0,0), glm::vec2(0,1),glm::vec2(1,1), glm::vec2(0,0), glm::vec2(1,1), glm::vec2(1,0),
        glm::vec2(0,0), glm::vec2(0,1),glm::vec2(1,1), glm::vec2(0,0), glm::vec2(1,1), glm::vec2(1,0),
        glm::vec2(0,0), glm::vec2(0,1),glm::vec2(1,1), glm::vec2(0,0), glm::vec2(1,1), glm::vec2(1,0)
    };

    Object murs(faces, uv_buffer_murs, path+"/texture1.jpg");

    ///////// Eau /////////
    vector<glm::vec3> eau = {
        glm::vec3(0.0f, 55.0f, 0.0f),
        glm::vec3(100.0f, 55.0f, 0.0f),
        glm::vec3(0.0f, 55.0f, 50.0f),
        glm::vec3(0.0f, 55.0f, 50.0f),
        glm::vec3(100.0f, 55.0f, 0.0f),
        glm::vec3(100.0f, 55.0f, 50.0f),

    };

    vector<glm::vec2> uv_buffer_eau = {
        glm::vec2(0,0), glm::vec2(0,1),glm::vec2(1,1), glm::vec2(0,0), glm::vec2(1,1), glm::vec2(1,0),
    };

    Object h2o(eau, uv_buffer_eau, path +"/eau.jpg");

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
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);

    //On autorise les tests de profondeur

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    float lastTime = glfwGetTime();
    float currentTime, deltaTime;

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){

        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;

        aquarium.update();

        //// controle souris /////
        controls.update(deltaTime, &shader);
        cam.computeMatrices(width, height);

        v = cam.getViewMatrix();
        p = cam.getProjectionMatrix();

        vp = p*v;

        ////////////////On commence par vider les buffers///////////////

        renderer.Clear();
        murs.SetMVP(vp, shader);
        renderer.Draw(va, murs, shader);

        h2o.SetMVP(vp, shader);
        renderer.Draw(va, h2o, shader);

        ////////////////Partie rafraichissement de l'image et des évènements///////////////
        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();
    }
    glfwTerminate();

    return 0;
}
