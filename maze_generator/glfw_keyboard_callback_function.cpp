#include "GlobalOpenGL.h"
#include <glm/glm.hpp>
#include <glm/vec3.hpp>

#include <vector>
#include <iostream>
#include <fstream>
#include "cMeshObject.h"
#include "cLightManager.h"

// These are a few things that need to be manipulated 
extern glm::vec3 g_cameraEye;
extern std::vector<cMeshObject*> g_pMeshesToDraw;
extern cLightManager* g_pLights;
const float tileSize = 0.75f;
const float rotationStep = glm::radians(90.0f);
const float scaleStep = 0.01f;
extern glm::vec3 targetPos;
extern unsigned int g_selectedObjectIndex;
extern unsigned int g_selectedLightIndex;

extern bool shouldCiels;

inline bool isShiftDown(int mods)
{
    if ((mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT)
    {
        return true;
    }

    return false;
}

inline bool isCtlDown(int mods)
{
    if ((mods & GLFW_MOD_CONTROL) == GLFW_MOD_CONTROL)
    {
        return true;
    }

    return false;
}

inline bool isAltDown(int mods)
{
    if ((mods & GLFW_MOD_ALT) == GLFW_MOD_ALT)
    {
        return true;
    }

    return false;
}

inline bool areAnyModifiersDown(int mods)
{
    if (isShiftDown(mods) || isCtlDown(mods) || isAltDown(mods))
    {
        return true;
    }

    return false;
}

inline void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);

    const float camera_speed = 0.5f;
    const float object_move_speed = 0.7f;
    


 

    if ((mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT)
    {
       
        // To aligned the props perfectly I made 2 keys that moves an object in the same direction
        // I did this solely for efficiency like placing for far and close distances
       
        if (key == GLFW_KEY_1) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.x -= 0.1;;

        if (key == GLFW_KEY_2) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.x += 0.1;

        if (key == GLFW_KEY_3) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.z -= 0.1;

        if (key == GLFW_KEY_4) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.z += 0.1;


        if (key == GLFW_KEY_5) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.y -= 0.1;

        if (key == GLFW_KEY_6) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.y += 0.1;


        if (key == GLFW_KEY_Q) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.x -= 0.01;;

        if (key == GLFW_KEY_W) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.x += 0.01;

        if (key == GLFW_KEY_E) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.z -= 0.01;

        if (key == GLFW_KEY_R)
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.z += 0.01;


        if (key == GLFW_KEY_T) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.y -= 0.01;

        if (key == GLFW_KEY_Y) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.y += 0.01;

        if (key == GLFW_KEY_F7)
            ::g_pMeshesToDraw[g_selectedObjectIndex]->position.y = 0;



        if (key == GLFW_KEY_S) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->scale -=0.0005;

        if (key == GLFW_KEY_F6) 
            ::g_pMeshesToDraw[g_selectedObjectIndex]->scale += 0.0005;
        //Rotations
        if (key == GLFW_KEY_B) // Rotate X
        {
            float& rot = ::g_pMeshesToDraw[g_selectedObjectIndex]->orientation.x;
            rot += rotationStep;
            if (rot >= glm::radians(360.0f)) rot -= glm::radians(360.0f);
        }

        if (key == GLFW_KEY_M) // Rotate Y
        {
            float& rot = ::g_pMeshesToDraw[g_selectedObjectIndex]->orientation.y;
            rot += rotationStep/2;
            if (rot >= glm::radians(360.0f)) rot -= glm::radians(360.0f);
        }

        if (key == GLFW_KEY_N) // Rotate Z
        {
            float& rot = ::g_pMeshesToDraw[g_selectedObjectIndex]->orientation.z;
            rot += rotationStep;
            if (rot >= glm::radians(360.0f)) rot -= glm::radians(360.0f);
        }
   
        // Iterate thru the vector of the meshees

        if (key == GLFW_KEY_P && action == GLFW_RELEASE)
        {
            if (::g_selectedObjectIndex >= ::g_pMeshesToDraw.size() - 1)
            {
                ::g_selectedObjectIndex = 0;
            }
            else
            {
                ++::g_selectedObjectIndex;
            }
        }

        if (key == GLFW_KEY_O && action == GLFW_RELEASE)
        {
            if (::g_selectedObjectIndex == 0)
            {
                ::g_selectedObjectIndex = ::g_pMeshesToDraw.size() - 1;
            }
            else
            {
                --::g_selectedObjectIndex;
            }
        }

        // This was my primary way of saving a file I commented it out so i accidenttly dont overwrite imp files
       /* if (key == GLFW_KEY_ENTER && action == GLFW_RELEASE)
        {
            std::ofstream mySaveFile("walls.txt");
         
            mySaveFile << ::g_pMeshesToDraw.size() << std::endl;

            for (int index = 0; index != ::g_pMeshesToDraw.size(); index++)
            {
                std::cout << ::g_pMeshesToDraw[index]->meshFileName << std::endl;
                std::cout << ::g_pMeshesToDraw[index]->position.x << std::endl;
                std::cout << ::g_pMeshesToDraw[index]->position.y << std::endl;
                std::cout << ::g_pMeshesToDraw[index]->position.z << std::endl;
                std::cout << ::g_pMeshesToDraw[index]->orientation.x << std::endl;
                std::cout << ::g_pMeshesToDraw[index]->orientation.y << std::endl;
                std::cout << ::g_pMeshesToDraw[index]->orientation.z << std::endl;
                std::cout << ::g_pMeshesToDraw[index]->scale << std::endl;


                mySaveFile << ::g_pMeshesToDraw[index]->meshFileName << std::endl;
                mySaveFile << ::g_pMeshesToDraw[index]->position.x << std::endl;
                mySaveFile << ::g_pMeshesToDraw[index]->position.y << std::endl;
                mySaveFile << ::g_pMeshesToDraw[index]->position.z << std::endl;
                mySaveFile << ::g_pMeshesToDraw[index]->orientation.x << std::endl;
                mySaveFile << ::g_pMeshesToDraw[index]->orientation.y << std::endl;
                mySaveFile << ::g_pMeshesToDraw[index]->orientation.z << std::endl;
                mySaveFile << ::g_pMeshesToDraw[index]->scale << std::endl;
            }
            mySaveFile.close();
        }*/
        // This is the function that basically only saves the props ie non wall/floor
        if (key == GLFW_KEY_F9 && action == GLFW_RELEASE)
        {
            std::ofstream mySaveFile("torches.txt");

            if (!mySaveFile.is_open()) {
                std::cerr << "Could not open torches.txt for saving!" << std::endl;
                return;
            }

            int savedCount = 0;

            for (cMeshObject* pMesh : g_pMeshesToDraw)
            {
                // I added a custom property to it which is set true for walls and floors 
                if (pMesh->bDoNotSave)
                    continue; 

                mySaveFile << pMesh->meshFileName << std::endl;
                mySaveFile << pMesh->position.x << std::endl;
                mySaveFile << pMesh->position.y << std::endl;
                mySaveFile << pMesh->position.z << std::endl;
                mySaveFile << pMesh->orientation.x << std::endl;
                mySaveFile << pMesh->orientation.y << std::endl;
                mySaveFile << pMesh->orientation.z << std::endl;
                mySaveFile << pMesh->scale << std::endl;

                ++savedCount;
            }

            mySaveFile.close();
           
        }

        // Loads a txt file no longer needed cuz I am doing them in main now

        //if (key == GLFW_KEY_L && action == GLFW_RELEASE)
        //{
        //    std::ifstream mySaveFile("nounusedmesh.txt");
        //    std::cout << "do";
        //    if (!mySaveFile.is_open())
        //    {
        //        std::cout << "Did not open scene file!" << std::endl;
        //        return;
        //    }

        //    for (cMeshObject* ptr : ::g_pMeshesToDraw) {
        //        delete ptr;
        //    }
        //    ::g_pMeshesToDraw.clear();

        //    int meshesInScene = 0;
        //    mySaveFile >> meshesInScene;

        //    for (int index = 0; index != meshesInScene; index++)
        //    {
        //        cMeshObject* pNewObject = new cMeshObject();

        //        mySaveFile >> pNewObject->meshFileName;
        //        mySaveFile >> pNewObject->position.x;
        //        mySaveFile >> pNewObject->position.y;
        //        mySaveFile >> pNewObject->position.z;
        //        mySaveFile >> pNewObject->orientation.x;
        //        mySaveFile >> pNewObject->orientation.y;
        //        mySaveFile >> pNewObject->orientation.z;
        //        mySaveFile >> pNewObject->scale;

        //        ::g_pMeshesToDraw.push_back(pNewObject);

        //  
        //    }

        //    mySaveFile.close();
        //}



     
    }

    if (!areAnyModifiersDown(mods))
    {
      
        // Camera controls
        if (key == GLFW_KEY_A)
        {
            ::g_cameraEye.x += camera_speed;
        }

        if (key == GLFW_KEY_D)
        {
            ::g_cameraEye.x -= camera_speed;
        }

        if (key == GLFW_KEY_W)
        {
            ::g_cameraEye.z += camera_speed;
        }

        if (key == GLFW_KEY_S)
        {
            ::g_cameraEye.z -= camera_speed;
        }

        if (key == GLFW_KEY_Q)
        {
            ::g_cameraEye.y += camera_speed;
        }

        if (key == GLFW_KEY_E)
        {
            ::g_cameraEye.y -= camera_speed;
        }
       

        /// <summary>
        /// This is the part where I do the callbacks 
        /// </summary>
      /*  if (key == GLFW_KEY_1) {
            ::g_cameraEye = glm::vec3(0.0f, 33.0f, 0.5f);
            ::targetPos = glm::vec3(0);
        }
        if (key == GLFW_KEY_2)
        {
            ::g_cameraEye = glm::vec3(-1.75f, 0.25f, -4.0f);
            targetPos = treePos + glm::vec3(0.0f, 0.5f, 0.0f);
        }
        if (key == GLFW_KEY_3)
        {
            ::g_cameraEye = glm::vec3(8.75f, 1.0f, -0.5f);
            targetPos = skel;
        }
        if (key == GLFW_KEY_4) {

            ::g_cameraEye = glm::vec3(-1.0, 0.25, -5.5);
            targetPos = biggestCrystal + glm::vec3(0.0f, 0.5f, 0.0f);
        }*/
        





    }
    if (key == GLFW_KEY_P && action == GLFW_PRESS) {

        shouldCiels = !shouldCiels;
    }

}