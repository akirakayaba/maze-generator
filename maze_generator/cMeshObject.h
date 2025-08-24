#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glad/glad.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "cVAOManager/cVAOManager.h"
#include "./TextureManager/cBasicTextureManager.h"

// CRC: Class, Responsibility, Collboration
// should usually be a noun (and just one thing)
class cMeshObject
{
	public:
	cMeshObject();
	std::string meshFileName;
	std::string uniqueName;
	glm::vec3 position;
	glm::vec3 orientation; // eurler axis
	//glm::vec3 scaleXYZ; 
	float scale; // uniform scale
	glm::vec3 colourRGB;

	bool bOverrideVertexModelColour;
	bool bIsWireframe;
	bool bIsVisible;
	bool bDoNotSave = false;

	//std::vector<cMeshObject*> vec_pChildObjects; // for later use potentially
};
extern cVAOManager* g_pMeshManager;
extern cBasicTextureManager* g_pTextManager;
void SetUpTexturesForObjetDraw(cMeshObject instance, GLint program, std::string);
void DrawMesh(cMeshObject* pMesh, GLint program, std::string);
