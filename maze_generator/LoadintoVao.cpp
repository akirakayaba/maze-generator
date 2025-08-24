#include "LoadIntoVao.h"

void LoadFilesIntoVAOManager(GLuint program)
{
    sModelDrawInfo Info;
    g_pMeshManager->LoadModelIntoVAO("assets/models/Floors/Floor.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Floors/Floor1.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Floors/Floor2.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Floors/Floor3.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Floors/Floor4.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Floors/Floor5.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Walls/Wall.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Walls/Wall1.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Walls/Wall2.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Walls/Wall3.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Walls/Wall4.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Walls/Wall5.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Isoshphere_smooth_xyz_n_rgba_uv.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/water_surface.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Item_Candle_01.ply",  Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Item_Bottle_Candle_01.ply",  Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Item_Bottle_Candle_02.ply" ,Info, program, true, true, true);

    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Item_Bag_02.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Item_Chalice_01.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Item_Cup_01.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Prop_Mug_01.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Prop_Tankard_01.ply", Info, program, true, true, true);
    
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Prop_Barrel_01.ply", Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Prop_Barrel_Half_01.ply", Info, program, true, true, true);

    g_pMeshManager->LoadModelIntoVAO("assets/models/dbs/SM_Prop_Skeleton_Ground_01.ply",  Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Plants/SM_Env_Plants_01.ply",  Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Plants/SM_Env_Plants_03.ply",  Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Plants/SM_Env_Grass_01.ply",  Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Plants/SM_Env_Grass_02.ply",  Info, program, true, true, true);
    g_pMeshManager->LoadModelIntoVAO("assets/models/Plants/SM_Env_Grass_03.ply",  Info, program, true, true, true);
    //g_pMeshManager->LoadModelIntoVAO("assets/models/Props_and_Decorations/SM_Prop_Barrel_Half_01.ply", Info, program, true, true, true);


}