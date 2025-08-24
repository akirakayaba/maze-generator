#include "GlobalOpenGL.h"
#include <glm/glm.hpp>
#include <glm/vec3.hpp>

#include <sstream>
#include "cLightManager.h"
#include "cMeshObject.h"
#include <random>

extern glm::vec3 g_cameraEye;
extern cLightManager* g_pLights;
extern std::vector<cMeshObject*> g_pMeshesToDraw;
extern unsigned int g_selectedObjectIndex;

void UpdateWindowTitle(GLFWwindow* window, cLightManager* lightManager) {
    std::stringstream ss;

    ss << "Cam("
        << g_cameraEye.x << ", "
        << g_cameraEye.y << ", "
        << g_cameraEye.z << ")  ";

    // Show selected object info if valid

    cMeshObject* pSelected = g_pMeshesToDraw[g_selectedObjectIndex];

    ss << "| Obj[" << g_selectedObjectIndex << "] Pos("
        << pSelected->position.x << ", "
        << pSelected->position.y << ", "
        << pSelected->position.z << ") Rot("
        << glm::degrees(pSelected->orientation.x) << ", "
        << glm::degrees(pSelected->orientation.y) << ", "
        << glm::degrees(pSelected->orientation.z) << ")";


    glfwSetWindowTitle(window, ss.str().c_str());
}

//float GetRandomFloat(float min = 0.001f, float max = 4.0f) {
//    static std::random_device rd;
//    static std::mt19937 gen(rd());
//    std::uniform_real_distribution<float> dist(min, max);
//    return dist(gen);
//}

std::pair<float, float> sinWave(float t, float cycleTime, float delay) {
    float PI = 3.14159265f;
    float omega = 2.0f * PI / cycleTime;

    float x = 0.5f * std::sin(omega * t - PI / 2) + 0.5f;
    float y = 0.5f * std::sin(omega * t - PI / 2 - omega * delay) + 0.5f;

    return { x, y };
}

