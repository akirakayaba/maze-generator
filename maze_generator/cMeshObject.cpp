#include "cMeshObject.h"
#include <iostream>


cMeshObject::cMeshObject()
{
	this->meshFileName = "";
	this->uniqueName = "";
	this->position = glm::vec3(0.0f);
	this->orientation = glm::vec3(0.0f);
	this->scale = 1.0f;
	this->colourRGB = glm::vec3(1.0f);

	this->bOverrideVertexModelColour = false;
	this->bIsWireframe = false;
	this->bIsVisible = true;
}

void SetUpTexturesForObjetDraw(cMeshObject instance, GLint program, std::string _name)
{
    //i havnt loaded the png yet
    //Dungeons_2_Texture_01_A.png
    try {
        GLuint txtID00 = g_pTextManager->getTextureIDFromName(_name);//name could be diffrent
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, txtID00);
        GLint textSampler2D_00_UL = glGetUniformLocation(program, "textSampler2D_00");
        glUniform1i(textSampler2D_00_UL, 0);

        {   // Texture sampler01:
            GLuint textID01 = ::g_pTextManager->getTextureIDFromName("water_pool.bmp");
            // Bind this texture to the sampler
            // Choose a texture unit... 
            // Unit: #1
            glActiveTexture(GL_TEXTURE1);	// GL_TEXTURE0 = 33984
            // Bind texture to tell texture unit what it's bound to
            glBindTexture(GL_TEXTURE_2D, textID01);    // Note: NOT GL_TEXTURE1

            // Get the sampler (shader) uniform location
            // uniform sampler2D textSampler2D_01;	
            GLint textSampler2D_01_UL = glGetUniformLocation(program, "textSampler2D_01");
            glUniform1i(textSampler2D_01_UL, 1);
        }
        /* auto currentTime = std::chrono::steady_clock::now();
         float t = std::chrono::duration<float>(currentTime - startTime).count();
         auto result = sinWave(t, 2.0f, 0.5f);*/

         // ... rest of your code ...
        GLint texMixRatios_UL = glGetUniformLocation(program, "texMixRatios");
        glUniform4f(texMixRatios_UL,
            1.0f,
            0.0f,
            0.0f,
            0.0f);
        //std::this_thread::sleep_for(std::chrono::milliseconds(50));

    }
    catch (...) {
        std::cout << "Exception at SetUpTexturesForObjetDraw()" << std::endl;
    }
}

void DrawMesh(cMeshObject* pCurrentMesh, GLint program, std::string _name)
{
    if (!pCurrentMesh->bIsVisible)
    {
        return;
    }


    glm::mat4 matModel;

    GLint Model_location = glGetUniformLocation(program, "mModel");

    GLint useOverrideColor_location = glGetUniformLocation(program, "bUseOverrideColor");
    GLint overrideColor_location = glGetUniformLocation(program, "colorOverride");

    if (pCurrentMesh->bOverrideVertexModelColour)
    {
        glUniform3f(overrideColor_location, pCurrentMesh->colourRGB.r,
            pCurrentMesh->colourRGB.g, pCurrentMesh->colourRGB.b);

        glUniform1f(useOverrideColor_location, GL_TRUE); // 1.0f

    }
    else
    {
        glUniform1f(useOverrideColor_location, GL_FALSE);
    }



    //         mat4x4_identity(m);
    matModel = glm::mat4(1.0f);

    glm::mat4 translation = glm::translate(glm::mat4(1.0f), pCurrentMesh->position);

    //mat4x4_rotate_Z(m, m, (float) glfwGetTime());
    glm::mat4 rotateX = glm::rotate(glm::mat4(1.0f),
        pCurrentMesh->orientation.x,
        glm::vec3(1.0f, 0.0f, 0.0f));

    glm::mat4 rotateY = glm::rotate(glm::mat4(1.0f),
        pCurrentMesh->orientation.y,
        glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 rotateZ = glm::rotate(glm::mat4(1.0f),
        pCurrentMesh->orientation.z,
        glm::vec3(0.0f, 0.0f, 1.0f));

    float uniformScale = pCurrentMesh->scale;
    glm::mat4 scaleXYZ = glm::scale(glm::mat4(1.0f),
        glm::vec3(uniformScale, uniformScale, uniformScale));

    matModel = matModel * translation * rotateX * rotateY * rotateZ * scaleXYZ;



    if (pCurrentMesh->bIsWireframe)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }


    glUniformMatrix4fv(Model_location, 1, GL_FALSE, glm::value_ptr(matModel));

    GLint mModelIt_location = glGetUniformLocation(program, "mModel_InverseTranpose");

    glm::mat4 matModelIt = glm::inverse(glm::transpose(matModel));
    glUniformMatrix4fv(mModelIt_location, 1, GL_FALSE, glm::value_ptr(matModelIt));
    SetUpTexturesForObjetDraw(*pCurrentMesh, program, _name);

    sModelDrawInfo modelToDraw;

    if (::g_pMeshManager->FindDrawInfoByModelName(pCurrentMesh->meshFileName,
        modelToDraw))
    {
        glBindVertexArray(modelToDraw.VAO_ID);
        glDrawElements(GL_TRIANGLES, modelToDraw.numberOfIndices,
            GL_UNSIGNED_INT, (void*)0);
        glBindVertexArray(0);
    }
}