#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "cMeshObject.h"

extern std::vector<cMeshObject*> g_pMeshesToDraw;

extern std::vector<cMeshObject*>ciels;
extern std::vector<glm::vec3> candles;
extern std::vector<glm::vec3> skeletons;

void LoadMazeFloorTiles(bool);