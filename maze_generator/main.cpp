#include "GlobalOpenGL.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>  
#include "cShaderManager/cShaderManager.h"
#include "cVAOManager/cVAOManager.h"
#include "cLightManager.h"
#include "cMeshObject.h"
#include "cLightHelper/cLightHelper.h"
#include <cstdlib>
#include <ctime>
#include <random>
#include "LayoutManager.h"
#include "./TextureManager/cBasicTextureManager.h"
#include "LoadTextures.h"
#include "glfw_keyboard_callback_function.cpp"
#include "LoadIntoVao.h"
#include "Utils.cpp"
#include "LightManipulator.h"
#include "cBasicFlyCamera.h"
#include "mouse_keyboard_async.h"


void error_callback(int error, const char* description) {
    std::cerr << "Error: " << description << std::endl;
}

std::map < std::string, std::string> txt_map;
std::vector<cMeshObject*>ciels;
std::vector<cMeshObject*> g_pMeshesToDraw;
cShaderManager* g_pTheShaderManager = nullptr;
cVAOManager* g_pMeshManager = nullptr;
cLightManager* g_pLights = nullptr;
cBasicTextureManager* g_pTextManager =nullptr;
cBasicFlyCamera* g_pFlyCamera;
/*cieling*/
bool shouldCiels;


std::vector<glm::vec3> candles;
std::vector<glm::vec3> skeletons;

glm::vec3 g_cameraEye = glm::vec3(0.0f, 2.5f, 0.5f);
unsigned int g_selectedObjectIndex = 0;
glm::vec3 targetPos;


int main() {
    shouldCiels = false;
    LoadMazeFloorTiles(true);
    glfwSetErrorCallback(error_callback);
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    GLFWwindow* window = glfwCreateWindow(800, 600, "INFO3111 Finals", nullptr, nullptr);
    if (!window) return -1;

    glfwMakeContextCurrent(window);
    /*fly camera*/
   // glfwSetKeyCallback(window, key_call_back);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetCursorEnterCallback(window, cursor_enter_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glfwSwapInterval(1);
    glfwSetKeyCallback(window, key_callback);
    glClearColor(0.529f, 0.808f, 0.980f, 1.0f); // light blue for debug/visibility

    // Set background color to sky blue
    g_pTheShaderManager = new cShaderManager();
    g_pTheShaderManager->setBasePath("assets/shaders/");
    cShaderManager::cShader vert_shader;
    vert_shader.fileName = "vertex_shader.glsl";

    cShaderManager::cShader frag_shader;
    frag_shader.fileName = "fragment_shader.glsl";

    g_pTheShaderManager->createProgramFromFile("shader1", vert_shader, frag_shader);
    GLuint program = g_pTheShaderManager->getIDFromFriendlyName("shader1");

    g_pMeshManager = new cVAOManager();
   /* g_pLights = new cLightManager();
    g_pLights->GetUniformLocations(program);*/
    //GLint doesGlow_UL = glGetUniformLocation(program, "doesGlow");

    LoadFilesIntoVAOManager(program);
    glEnable(GL_DEPTH_TEST);
   
    g_pTextManager = new cBasicTextureManager();

    /*Loading all the textures here*/
    loadAllTextures();
    loadLights(program);
    /*initalized fly camera*/
    g_pFlyCamera = new cBasicFlyCamera();
    g_pFlyCamera->setEyeLocation(g_cameraEye);
    /*Load textures for a skybox*/
    std::string error{ "" };
    //g_pTextManager->SetBasePath("assets/textures/CubeMaps");
    //btw there is a pattern for the textures loading more likr an order
    try {
        glGetError(); // Clear any existing errors

        if (!g_pTextManager->CreateCubeTextureFromBMPFiles("Space",
            "SpaceBox_right1_posX.bmp", "SpaceBox_left2_negX.bmp",
            "SpaceBox_top3_posY.bmp", "SpaceBox_bottom4_negY.bmp",
            "SpaceBox_front5_posZ.bmp", "SpaceBox_back6_negZ.bmp",
            true, error))
        {
            std::cout << "Didn't load Space texture because: " << error << std::endl;
        }

        GLenum glError = glGetError();
        if (glError != GL_NO_ERROR) {
            std::cout << "OpenGL error after skybox loading: " << glError << std::endl;
        }

        // Reset state
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    catch (...) {
        std::cerr << "Exception during skybox loading: " << error << std::endl;
        // Reset state even on exception
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    cMeshObject* pSkyBoxMesh = new cMeshObject();
    pSkyBoxMesh->uniqueName = "skybox_mesh";
    pSkyBoxMesh->meshFileName = "assets/models/Isoshphere_smooth_xyz_n_rgba_uv.ply";
    pSkyBoxMesh->scale = 500.0f;
    // We AREN'T going to use these...
    // Will add it but it's invisible
    pSkyBoxMesh->bIsVisible = false;
    //pSkyBoxMesh->bIsWireframe = true;
    ::g_pMeshesToDraw.push_back(pSkyBoxMesh);
    for (auto& t : txt_map)std::cout << t.second << std::endl;
    while (!glfwWindowShouldClose(window)) {
      
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(program);

        glm::mat4 matProj = glm::perspective(0.6f, (float)width / height, 1.0f, 1000.0f);
      
        glm::mat4 matView = glm::lookAt(
            g_pFlyCamera->getEyeLocation(),
            g_pFlyCamera->getTargetLocation(),
            glm::vec3(0.0f, 1.0f, 0.0f) 
        );
          glUniformMatrix4fv(glGetUniformLocation(program, "mProj"), 1, GL_FALSE, glm::value_ptr(matProj));
        glUniformMatrix4fv(glGetUniformLocation(program, "mView"), 1, GL_FALSE, glm::value_ptr(matView));
        glUniform3f(glGetUniformLocation(program, "eyeLocation"), g_cameraEye.x, g_cameraEye.y, g_cameraEye.z);


        g_pLights->UpdateShaderUniforms(program);
            for (cMeshObject* pMesh : g_pMeshesToDraw) {
                auto found = txt_map.find(pMesh->meshFileName);
                if (found != txt_map.end()) {
                    DrawMesh(pMesh, program, found->second);
                }
                // Or handle the case where the key isn't found
            }
            if (shouldCiels) {
                for (cMeshObject* c : ciels)
                {
                    auto found = txt_map.find(c->meshFileName);
                    if (found != txt_map.end()) {
                        DrawMesh(c, program, found->second);
                    }
                }
            }

        GLint bIsSkyboxObject_UL = glGetUniformLocation(program, "bIsSkyboxObject");
        glUniform1f(bIsSkyboxObject_UL, (GLfloat)GL_TRUE);  // Or 1.0f

        if (pSkyBoxMesh != NULL)
        {
            pSkyBoxMesh->bIsVisible = true;

            // Move this mesh to where the camera is
            pSkyBoxMesh->position = g_cameraEye;

            // The skybox textue likely won't change, so we are setting it once at the start
//            GLuint skyBoxTexture_ID = ::g_pTheTextures->getTextureIDFromName("SunnyDay");
            GLuint skyBoxTexture_ID = ::g_pTextManager->getTextureIDFromName("Space");

            // Chose a unique texture unit. Here I pick 20 just because...
            glActiveTexture(GL_TEXTURE20);
            // Note this ISN'T GL_TEXTURE_2D
            glBindTexture(GL_TEXTURE_CUBE_MAP, skyBoxTexture_ID);

            // uniform samplerCube skyboxCubeTexture;
            GLint skyboxCubeTexture_UL = glGetUniformLocation(program, "skyboxCubeTexture");
            glUniform1i(skyboxCubeTexture_UL, 20);   // (Uniform ID, Texture Unit #)

            DrawMesh(pSkyBoxMesh, program, "");


            pSkyBoxMesh->bIsVisible = false;

        }//if (pSkyBox != NULL)

        glUniform1f(bIsSkyboxObject_UL, (GLfloat)GL_FALSE);  // Or 0.0f
        UpdateWindowTitle(window, g_pLights);

        glfwSwapBuffers(window);
        glfwPollEvents();


        handleKeyboardAsync(window);
        handleMouseAsync(window);
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}







