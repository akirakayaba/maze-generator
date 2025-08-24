#pragma once
#include <string>
#include <iostream>
#include <vector>

#include "./TextureManager/cBasicTextureManager.h"

extern cBasicTextureManager* g_pTextManager;
extern std::map<std::string, std::string> txt_map;

void loadAllTextures();