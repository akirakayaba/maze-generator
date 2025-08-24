#include "LoadTextures.h"


void loadAllTextures() {
	//Dungeons_2_Texture_01_A.bmp
    try {
        for (std::pair <std::string, std::string> txt : txt_map) {
            g_pTextManager->SetBasePath("assets/models/Textures");
            g_pTextManager->Create2DTextureFromBMPFile(txt.second, true);
        }
    }
    catch (...) { std::cout << "There is a problem with the textures" << std::endl; }
}