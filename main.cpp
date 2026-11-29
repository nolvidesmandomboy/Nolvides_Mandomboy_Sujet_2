#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

#include "camera.h"
#include "pilotcontrols.h"
#include "shader.h"
#include "fpscontrols.h"
#include "navigationcontrols.h"
#include "object.h"
#include "pointlight.h"

#include "renderer.h"

using namespace std;

int main()
{
    string path = "C:/Users/dell/Simulateur_d_Avion";
/////////////////////////Initialisation de GLFW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if(!glfwInit()){
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }


    glfwWindowHint(GLFW_SAMPLES, 4); //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //version core

    // Cull triangles which normal is not towards the camera
    glEnable(GL_CULL_FACE);


/////////////////////////Ouverture de la fenêtre/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //définition de la taille de la fenêtre
    int width;
    int height;

    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary,nullptr,nullptr, &width, &height);


    GLFWwindow* window = glfwCreateWindow(width,height,"OpenGL_API",NULL,NULL);
    glfwSwapInterval(1);
    if (window==NULL){
        fprintf(stderr, "Failed to open GLFW window. If you have an Intel GPU, they are not 3.3 compatible. Try the 2.1 version of the tutorials.\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);



/////////////////////////Initialisation de GLEW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //Initialise GLEW
    glewExperimental=true;
    if (glewInit() != GLEW_OK){
        fprintf(stderr, "Failed to initialize GLEW\n");
        return -1;
    }


/////////////////////////Création du renderer, qui permettra de faire les dessins///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    VertexArray va;
    va.Bind();


    Renderer renderer;


/////////////////////////Instenciation de la camera///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Camera camera(width, height);

    // Ajout des contrôles à la caméra
    camera.position = glm::vec3(0.0f, 4.0f, 12.0f);
    camera.verticalAngle = -0.32f;

/////////////////////////Instenciation des shaders///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Shader shader(path+"/shaders/SimpleVertexShader.vertexshader", path+"/shaders/SimpleFragmentShader.fragmentshader");
    shader.Bind();



    camera.Bind(&shader);



    shader.Unbind();
    shader.Bind();


    //Object o(path+"/obj/suzanne.obj",path+"/textures/texture_suzanne.png");
    Object o(path+"/obj/Avion_Geodata.obj", path+"/textures/GEODATA-1-scaled.jpg");
    //Object o(path+"/obj/dora1.obj",path+"/textures/dora1.png");
    //Object o2("/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/obj/dora2.obj","/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/textures/dora2.png");
    //Object o("/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/obj/cube2.obj","/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/textures/marbre.png");

    //Changement de position du singe
    //o.position.y = 2.0f;

    //Réduction de l'avion
    o.scale = 0.10f;

    // position de l'avion
    o.position = glm::vec3(0.0f, 5.0f, 0.0f);

    //plan carré pour la terre
    const float tailleTerre = 200.0f;
    const float h = tailleTerre / 2.0f;

    // Sommets, UV et normales de la terre
    std::vector<glm::vec3> terreSommets = {
        glm::vec3(-h, 0, -h), glm::vec3(-h, 0,  h), glm::vec3( h, 0,  h),
        glm::vec3(-h, 0, -h), glm::vec3( h, 0,  h), glm::vec3( h, 0, -h)
    };


    std::vector<glm::vec2> terreUVs = {
        glm::vec2(0, 1), glm::vec2(0, 0), glm::vec2(1, 0),
        glm::vec2(0, 1), glm::vec2(1, 0), glm::vec2(1, 1)
    };


    std::vector<glm::vec3> terreNormales(6, glm::vec3(0, 1, 0));

    Object terre(terreSommets, terreUVs, terreNormales, path+"/textures/carte_monde.jpg");

    glm::mat4 p = camera.getProjectionMatrix();
    glm::mat4 v = camera.getViewMatrix();
    glm::mat4 m = o.getModelMatrix();

    glm::mat4 mvp = p*v*m;




    //shader.setUniformMat4f("MVP",mvp);

    shader.setUniformMat4f("MVP",mvp);
    shader.setUniformMat4f("M", m);

    //créaton du soleil
    const float hauteurSoleil = 1000.0f;
    const float rayonOrbite   = 1000.0f;
    const float vitesseSoleil = 0.3f;
    PointLight pl(glm::vec3(rayonOrbite,hauteurSoleil,0.0f), glm::vec3(1,1,1), 2000000.0f);
    pl.Bind(&shader);



/////////////////////////On crée les contrôles/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        PilotControls controls(window, &camera, &o);

        // controls.setSpeed(30.0f);

/////////////////////////Boucle de rendu/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////




    // Assure que l'on peut capturer la touche d'échappement enfoncée ci-dessous
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    //On indique la couleur de fond
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);

    //On autorise les tests de profondeur

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    float lastTime = glfwGetTime();
    float currentTime, deltaTime;
    camera.Bind(&shader);

    glm::vec3 lumiereAmbiante(0.2f, 0.2f, 0.2f);
    shader.setUniform3fv("ambiantLight", lumiereAmbiante);

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){



        ////////////////On commence par update le temps///////////////

        renderer.Clear();



        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;

        float angleSoleil = (float)currentTime * vitesseSoleil;
        pl.position = glm::vec3(rayonOrbite * glm::cos(angleSoleil),
        hauteurSoleil, rayonOrbite * glm::sin(angleSoleil));

        pl.Bind(&shader);

        ////////////////On bouge la camera///////////////

        //o.rotationAngles.y=currentTime;
        camera.computeMatrices(width, height);
        p = camera.getProjectionMatrix();
        v = camera.getViewMatrix();





        ////////////////On dessine///////////////

        glm::mat4 mTerre = terre.getModelMatrix();
        shader.setUniformMat4f("MVP", p*v*mTerre);
        shader.setUniformMat4f("M", mTerre);
        renderer.Draw(va, terre, shader);



        m = o.getModelMatrix();
        shader.setUniformMat4f("MVP", p*v*m);
        shader.setUniformMat4f("M", m);
        renderer.Draw(va, o, shader);

        controls.update(deltaTime, &shader);

        ////////////////Partie rafraichissement de l'image et des évènements///////////////

        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();
    }
    glfwTerminate();




    return 0;
}
