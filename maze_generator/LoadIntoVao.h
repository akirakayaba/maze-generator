#pragma once
#include <glad/glad.h>
#include "cVAOManager/cVAOManager.h"

extern cVAOManager* g_pMeshManager;

void LoadFilesIntoVAOManager(GLuint program);