#pragma once
#include "cLightManager.h"
#include "cmeshObject.h"

#include <glad/glad.h>
#include <chrono>
//#include "DayNightCycle.h"

extern cLightManager* g_pLights;
extern glm::vec4 celestial_one;
extern std::vector<cMeshObject> allIlluminates;
extern std::vector<glm::vec3> candles;
extern std::vector<glm::vec3> skeletons;
//extern DayNightCycle* g_dayNightCycle;

void loadLights(GLint program);
//void updateSpotlights();
