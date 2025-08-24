#include "LightManipulator.h"
//#include  "transforms.h"
//#include "../Utils/Util.h"
#include <GLFW/glfw3.h>
#include <iostream>

// Add the day/night cycle declaration
//extern DayNightCycle* g_dayNightCycle;

void loadLights(GLint program) {
	g_pLights = new cLightManager();
	g_pLights->GetUniformLocations(program);
	/*y is the upvector*/
	// Initialize the sun light at index 0 (but keep it turned off initially)
	g_pLights->theLights[0].position = glm::vec4(0.0f, 55.0f, 0.0f, 1.0f);
	g_pLights->theLights[0].diffuse = glm::vec4(1.0f, 1.0f, 0.9f, 1.0f);
	g_pLights->theLights[0].specular = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	g_pLights->theLights[0].atten = glm::vec4(0.0f, 0.01f, 0.001f, 150.0f);
	//g_pLights->theLights[0].direction = glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
	g_pLights->theLights[0].param1.x = 0.0f;
	g_pLights->theLights[0].param2.x = 1.0f; // Keep sun turned off
	//lightManager->theLights[0].name = "sun";
	int lightIndex = 0;
	for (size_t i = 1; i < 12; i++)
	{
		candles[i].y += 1.2f;
		g_pLights->theLights[i].position = glm::vec4(candles[i], 1.0f);
		g_pLights->theLights[i].diffuse = glm::vec4(0.886f, 0.502f, 0.184f, 1.0f);
		g_pLights->theLights[i].atten = glm::vec4(0.0f, 1.0f, 1.0f, 1.0f);
		g_pLights->theLights[i].specular = glm::vec4(0.0f, 0.0f, 0.0f, 10000.0f);
		g_pLights->theLights[i].param1.x = 0.0f; // Point light
		g_pLights->theLights[i].param2.x = 1.0f; // Turn on
		g_pLights->theLights[i].name = "flame"; // Turn on

		lightIndex = i;
	};
	std::cout << skeletons.size() << std::endl;
	for (size_t i = 0; i < 3; i++)
	{
		skeletons[i].y += 2.5;
		g_pLights->theLights[lightIndex].position = glm::vec4(skeletons[i], 1.0f);

		g_pLights->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.94f, 0.87f, 1.0f);
		g_pLights->theLights[lightIndex].specular = glm::vec4(0.0f, 0.0f, 0.0f, 0.0f);
		// Different angled direction for each spotlight
		glm::vec3 angledDirection;
		if (i == 0) {
			angledDirection = glm::normalize(glm::vec3(0.3f, -1.0f, 0.2f)); // NE angle
		}
		else if (i == 1) {
			angledDirection = glm::normalize(glm::vec3(-0.2f, -1.0f, 0.4f)); // SW angle  
		}
		else { // i == 2
			angledDirection = glm::normalize(glm::vec3(0.1f, -1.0f, -0.3f)); // NW angle
		}
		g_pLights->theLights[lightIndex].direction = glm::vec4(angledDirection, 0.0f);
		g_pLights->theLights[lightIndex].atten = glm::vec4(1.0f, 0.0f, 0.0f, 2000.0f);

		// SPOTLIGHT PARAMETERS - will be modified by day/night cycle
		g_pLights->theLights[lightIndex].param1 = glm::vec4(1.0f, 30.0f, 40.0f, 1.0f);
		g_pLights->theLights[lightIndex].param2.x = 1.0f; // Turn on
		g_pLights->theLights[lightIndex].name = "spotlight"; // Set name for identification

		lightIndex++;
	}
}


//void updateSpotlights() {
//	if (g_dayNightCycle && lightManager) {
//		// Get current day/night cycle values
//		float intensity = g_dayNightCycle->getSpotlightIntensity();
//		float innerAngle = g_dayNightCycle->getSpotlightInnerAngle();
//		float outerAngle = g_dayNightCycle->getSpotlightOuterAngle();
//		glm::vec3 directionOffset = g_dayNightCycle->getSpotlightDirectionOffset();
//
//		// Update all spotlights (trees, barrels, etc.)
//		// Start from index 1 to skip the sun light at index 0
//		for (size_t i = 1; i < 120; i++) {
//			// Only update spotlights (param1.x == 1.0f), not point lights or flames
//			if (lightManager->theLights[i].param1.x == 1.0f &&
//				lightManager->theLights[i].name == "spotlight" &&
//				lightManager->theLights[i].param2.x == 1.0f) { // Make sure light is on
//
//				// Store original diffuse color (we need to store this somewhere to avoid cumulative changes)
//				// For now, we'll calculate based on the warm halogen color
//				glm::vec4 baseDiffuse = glm::vec4(1.0f, 0.94f, 0.87f, 1.0f);
//
//				// Adjust intensity while preserving color
//				lightManager->theLights[i].diffuse = glm::vec4(
//					baseDiffuse.r * intensity,
//					baseDiffuse.g * intensity,
//					baseDiffuse.b * intensity,
//					baseDiffuse.a
//				);
//
//				// Update spotlight angles for elliptical shape
//				lightManager->theLights[i].param1.y = innerAngle; // Inner angle
//				lightManager->theLights[i].param1.z = outerAngle; // Outer angle
//
//				// Update direction for elliptical/angled effect
//				// Normalize the direction offset and apply it
//				glm::vec3 normalizedOffset = glm::normalize(directionOffset);
//				lightManager->theLights[i].direction = glm::vec4(normalizedOffset, 0.0f);
//			}
//		}
//	}
//}