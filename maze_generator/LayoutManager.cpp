#include "LayoutManager.h"
#include <glm/ext/vector_float3.hpp>
void LoadPool() {


}

void LoadMazeFloorTiles(bool ceil)
{
    // Reading in the maze file
    std::vector<std::string> maze;
    std::ifstream mazeFile("assets/test.txt");

    if (!mazeFile.is_open()) {
        std::cerr << "Error: Could not open maze file 'assets/maze.txt'" << std::endl;
        return;
    }

    std::string line;
    while (std::getline(mazeFile, line)) {
        if (!line.empty()) {
            maze.push_back(line);
        }
    }
    mazeFile.close();

    if (maze.empty()) {
        std::cerr << "Error: Maze file is empty or could not be read" << std::endl;
        return;
    }

    std::cout << "Loaded maze with " << maze.size() << " rows" << std::endl;
    // I positioned them using a grid system each tile width is this 
    
    float floorY = 0.0f;
    float g_Scale = 0.003;
    float baseOffset = 0.75f * (g_Scale / 0.0015f);
    float tileSize = baseOffset;
    int mazeWidth = maze[0].length();
    int mazeHeight = maze.size();
    float centerOffsetX = -(mazeWidth * tileSize) / 2.0f;
    float centerOffsetZ = -(mazeHeight * tileSize) / 2.0f;

    // To make sure I am using 6 diff. models I made a pool for each of them
    std::vector<std::string> floorModels = {
        "assets/models/Floors/Floor.ply",
        "assets/models/Floors/Floor1.ply",
        "assets/models/Floors/Floor2.ply",
        "assets/models/Floors/Floor3.ply",
        "assets/models/Floors/Floor4.ply",
        "assets/models/Floors/Floor5.ply",
    };

    std::vector<std::string> wallModels = {
       "assets/models/Walls/Wall.ply",
       "assets/models/Walls/Wall1.ply",
       "assets/models/Walls/Wall2.ply",
       "assets/models/Walls/Wall3.ply",
       "assets/models/Walls/Wall4.ply",
       "assets/models/Walls/Wall5.ply",
    };

    std::vector<std::string> candleModels = {
       "assets/models/Props_and_Decorations/SM_Item_Candle_01.ply",
       "assets/models/Props_and_Decorations/SM_Item_Bottle_Candle_01.ply",
       "assets/models/Props_and_Decorations/SM_Item_Bottle_Candle_02.ply"
    };
    std::vector<std::string> propModels = {
    "assets/models/Props_and_Decorations/SM_Item_Bag_02.ply",
    "assets/models/Props_and_Decorations/SM_Item_Chalice_01.ply",
    "assets/models/Props_and_Decorations/SM_Item_Cup_01.ply",
    "assets/models/Props_and_Decorations/SM_Prop_Mug_01.ply",
    "assets/models/Props_and_Decorations/SM_Prop_Tankard_01.ply",
    };
    std::vector<std::string> barrelModels = {
      "assets/models/Props_and_Decorations/SM_Prop_Barrel_01.ply",
      "assets/models/Props_and_Decorations/SM_Prop_Barrel_Half_01.ply"
    };

    std::vector<std::string> plantModels = {
        "assets/models/Plants/SM_Env_Plants_01.ply",
        "assets/models/Plants/SM_Env_Plants_03.ply",
        "assets/models/Plants/SM_Env_Grass_01.ply",
        "assets/models/Plants/SM_Env_Grass_02.ply",
        "assets/models/Plants/SM_Env_Grass_03.ply"
    };
    //assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply
    // This is a variable that makes is responsible for making sure that different wall/floor models are rendered
    int count = 0;
    int candleCount = 0;
    int barrelCount = 0;
    for (int row = 0; row < mazeHeight; row++) {
        for (int col = 0; col < mazeWidth; col++) {
            char tile = maze[row][col];

            glm::vec3 position = glm::vec3(
                centerOffsetX + col * tileSize,
                floorY,
                centerOffsetZ + row * tileSize
            );

            bool isTop = (row == 0);
            bool isRight = (col == mazeWidth - 1);
            bool isLeft = (col == 0);
            bool isBottom = ((row == mazeHeight - 1));


            bool isCorner =
                (row == 0 && col == 0) ||
                (row == 0 && col == mazeWidth - 1) ||
                (row == mazeHeight - 1 && col == 0) ||
                (row == mazeHeight - 1 && col == mazeWidth - 1);
            if (ceil) {
                if (tile == '.' || tile == 'K' || tile == 'C') {
                    // Getting an index from the vector for a floor
                    int floorIndex = std::min(count / 40, (int)floorModels.size() - 1);

                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = floorModels[floorIndex];
                    pFloorTile->position = position;
                    pFloorTile->position.y += baseOffset;
                    pFloorTile->scale = g_Scale;
                    pFloorTile->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    ciels.push_back(pFloorTile);
                    count++;
                }
            }

            if (tile == '.' || tile == 'K' || tile == 'C'|| tile == 'I'
                || tile == 'G' || tile == 'V' || tile == 'A' || tile == 'J'
                || tile == 'v' || tile == 'a' || tile == 'j' || tile == 'B'
                ||tile == 'S') {
                // Getting an index from the vector for a floor
                int floorIndex = std::min(count / 40, (int)floorModels.size() - 1);

                cMeshObject* pFloorTile = new cMeshObject();
                pFloorTile->meshFileName = floorModels[floorIndex];
                pFloorTile->position = position;
                if(tile == 'C')pFloorTile->position.y -= baseOffset;
                pFloorTile->scale = g_Scale;
                pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                pFloorTile->bOverrideVertexModelColour = true;
                pFloorTile->bIsVisible = true;
                pFloorTile->bDoNotSave = true;
                g_pMeshesToDraw.push_back(pFloorTile);
                if (tile == 'C') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = "assets/models/water_surface.ply";
                    pFloorTile->position = position;
                    pFloorTile->position.y -= 0.20f;
                    pFloorTile->scale = g_Scale * 2;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                }
                if (tile == 'I') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = candleModels[(candleCount + 1) % candleModels.size()];
                    pFloorTile->position = position;
                    //pFloorTile->position.y += (baseOffset * 2);
                    pFloorTile->position.z -= (baseOffset / 2);
                    pFloorTile->scale = 3.0f;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                    //pFloorTile->position.y += (baseOffset);
                    candles.push_back(pFloorTile->position);
                    candleCount++;
                }
                if (tile == 'G') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = propModels[0];
                    pFloorTile->position = position;
                    //pFloorTile->position.y += (baseOffset * 2);
                    pFloorTile->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile->scale = 2.0f;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                    //pFloorTile->position.y += (baseOffset);
                    //candles.push_back(pFloorTile->position);
                    //candleCount++;
                }
                if (tile == 'V' || tile == 'v') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = propModels[1];
                    pFloorTile->position = position;
                    if(tile == 'v')pFloorTile->orientation.z -= 45;
                    //pFloorTile->position.y += (baseOffset * 2);
                    pFloorTile->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile->scale = 2.0f;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                    //pFloorTile->position.y += (baseOffset);
                    //candles.push_back(pFloorTile->position);
                    //candleCount++;
                }
                if (tile == 'A' || tile == 'a') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = propModels[2];
                    pFloorTile->position = position;
                    if (tile == 'a')pFloorTile->orientation.z -= 45;
                    //pFloorTile->position.y += (baseOffset * 2);
                    pFloorTile->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile->scale = 2.0f;//g_Scale*1.5f;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                    //pFloorTile->position.y += (baseOffset);
                    //candles.push_back(pFloorTile->position);
                    //candleCount++;
                }
                if (tile == 'J' || tile == 'j') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = propModels[3];
                    pFloorTile->position = position;
                    if (tile == 'j')pFloorTile->orientation.z -= 45;
                    //pFloorTile->position.y += (baseOffset * 2);
                    pFloorTile->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile->scale = 0.0125f;//g_Scale*1.5f;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                    //pFloorTile->position.y += (baseOffset);
                    //candles.push_back(pFloorTile->position);
                    //candleCount++;
                }
                if (tile == 'B') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = barrelModels[(barrelCount + 1) % barrelModels.size()];
                    pFloorTile->position = position;
                    //if (tile == 'j')pFloorTile->orientation.z -= 45;
                    //pFloorTile->position.y += (baseOffset * 2);
                    pFloorTile->position.z -= (baseOffset / 2) + 0.2;
                    pFloorTile->scale = 0.0125f;//g_Scale*1.5f;
                    if (pFloorTile->meshFileName == "assets/models/Props_and_Decorations/SM_Prop_Barrel_Half_01.ply")
                        pFloorTile->scale = 1.0f;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                    //pFloorTile->position.y += (baseOffset);
                    //candles.push_back(pFloorTile->position);
                    barrelCount++;
                }
                if (tile == 'S') {
                    cMeshObject* pFloorTile = new cMeshObject();
                    pFloorTile->meshFileName = "assets/models/dbs/SM_Prop_Skeleton_Ground_01.ply";
                    pFloorTile->position = position;
                    //pFloorTile->position.y += (baseOffset * 2);
                    pFloorTile->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile->scale = 1.0f;
                    pFloorTile->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile->bOverrideVertexModelColour = true;
                    pFloorTile->bIsVisible = true;
                    pFloorTile->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile);
                    //pFloorTile->position.y += (baseOffset);
                    skeletons.push_back(pFloorTile->position);
                    //candleCount++;

                    cMeshObject* pFloorTile2 = new cMeshObject();
                    pFloorTile2->meshFileName = plantModels[0];
                    pFloorTile2->position = position;
                    //pFloorTile2->position.y += (baseOffset * 2);
                    pFloorTile2->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile2->scale = 1.0f;
                    pFloorTile2->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile2->bOverrideVertexModelColour = true;
                    pFloorTile2->bIsVisible = true;
                    pFloorTile2->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile2);

                    cMeshObject* pFloorTile3 = new cMeshObject();
                    pFloorTile3->meshFileName = plantModels[1];
                    pFloorTile3->position = position;
                    //pFloorTile3->position.y += (baseOffset * 2);
                    pFloorTile3->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile3->scale = 0.5f;
                    pFloorTile3->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile3->bOverrideVertexModelColour = true;
                    pFloorTile3->bIsVisible = true;
                    pFloorTile3->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile3);

                    cMeshObject* pFloorTile4 = new cMeshObject();
                    pFloorTile4->meshFileName = plantModels[3];
                    pFloorTile4->position = position;
                    //pFloorTile4->position.y += (baseOffset * 2);
                    pFloorTile4->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile4->position.x += (baseOffset / 2) + 0.4;
                    pFloorTile4->scale = 0.5f;
                    pFloorTile4->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile4->bOverrideVertexModelColour = true;
                    pFloorTile4->bIsVisible = true;
                    pFloorTile4->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile4);

                    cMeshObject* pFloorTile5 = new cMeshObject();
                    pFloorTile5->meshFileName = plantModels[2];
                    pFloorTile5->position = position;
                    //pFloorTile5->position.y += (baseOffset * 2);
                    pFloorTile5->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile5->position.x -= (baseOffset / 2) + 1.0;
                    pFloorTile5->scale = 1.0f;
                    pFloorTile5->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile5->bOverrideVertexModelColour = true;
                    pFloorTile5->bIsVisible = true;
                    pFloorTile5->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile5);


                    cMeshObject* pFloorTile6 = new cMeshObject();
                    pFloorTile6->meshFileName = plantModels[4];
                    pFloorTile6->position = position;
                    //pFloorTile6->position.y += (baseOffset * 2);
                    pFloorTile6->position.z -= (baseOffset / 2) + 0.4;
                    pFloorTile6->scale = 1.0f;
                    pFloorTile6->colourRGB = glm::vec3(1.0f); // Light gray
                    pFloorTile6->bOverrideVertexModelColour = true;
                    pFloorTile6->bIsVisible = true;
                    pFloorTile6->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(pFloorTile6);
                }
                count++;
            }



            // This is a pillar case
            if (tile == 'X' || tile == 'O' ||tile == 'K') {

                if (isCorner) {}

                else if (isTop) {
                    glm::vec3 basePos = position;
                    cMeshObject* w = new cMeshObject();
                    if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                    else w->meshFileName = wallModels[1];
                    w->position = basePos + glm::vec3(-baseOffset, 0.0f, 0.0f);
                    w->orientation = glm::vec3(0.0f, glm::radians(180.0f), 0.0f);
                    w->scale = g_Scale;
                    w->colourRGB = glm::vec3(0.9f);
                    w->bOverrideVertexModelColour = true;
                    w->bIsVisible = true;
                    w->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(w);
                    count++;

                }
                else if (isBottom) {


                    {
                        glm::vec3 basePos = position;
                        cMeshObject* w = new cMeshObject();
                        if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                        else w->meshFileName = wallModels[1];
                        w->position = basePos + glm::vec3(0.0f, 0.0f, -baseOffset);
                        w->orientation = glm::vec3(0.0f, glm::radians(0.0f), 0.0f);
                        w->scale = g_Scale;
                        w->colourRGB = glm::vec3(0.9f);
                        w->bDoNotSave = true;
                        w->colourRGB = glm::vec3(1.0f, 0.0f, 0.0f);
                        w->bOverrideVertexModelColour = true;
                        w->bIsVisible = true;

                        g_pMeshesToDraw.push_back(w);
                        count++;
                    }

                }

                else if (isLeft) {

                    glm::vec3 basePos = position;
                    cMeshObject* w = new cMeshObject();
                    if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                    else w->meshFileName = wallModels[1];
                    w->position = basePos;
                    w->orientation = glm::vec3(0.0f, glm::radians(270.0f), 0.0f);
                    w->scale = g_Scale;
                    w->colourRGB = glm::vec3(0.9f);
                    w->bOverrideVertexModelColour = true;
                    w->bIsVisible = true;
                    w->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(w);
                    count++;

                }
                else if (isRight) {

                    glm::vec3 basePos = position;
                    cMeshObject* w = new cMeshObject();
                    if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                    else w->meshFileName = wallModels[1];
                    w->position = basePos + glm::vec3(-baseOffset, 0.0f, -baseOffset);
                    w->orientation = glm::vec3(0.0f, glm::radians(90.0f), 0.0f);
                    w->scale = g_Scale;
                    w->colourRGB = glm::vec3(0.9f);
                    w->bOverrideVertexModelColour = true;
                    w->bIsVisible = true;
                    w->bDoNotSave = true;
                    g_pMeshesToDraw.push_back(w);
                    count++;

                }
                else {
                    int wallIndex = std::min(count / 40, (int)wallModels.size() - 1);

                    // This holds Base position of the pillar
                    glm::vec3 basePos = position;

                    // Wall 1 
                    {
                        // _ (BottomWall)
                        cMeshObject* w = new cMeshObject();
                        if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                        else w->meshFileName = wallModels[1];
                        w->position = basePos + glm::vec3(-baseOffset, 0.0f, 0.0f);
                        if (tile == 'K')w->position.y -= baseOffset;
                        w->orientation = glm::vec3(0.0f, glm::radians(180.0f), 0.0f);
                        w->scale = g_Scale;
                        w->colourRGB = glm::vec3(0.9f);
                        w->bOverrideVertexModelColour = true;
                        w->bIsVisible = true;
                        w->bDoNotSave = true;
                        g_pMeshesToDraw.push_back(w);


                        cMeshObject* pFloorTile = new cMeshObject();
                        pFloorTile->meshFileName = "assets/models/Floors/Floor.ply";
                        pFloorTile->position = position;
                        pFloorTile->position.y += baseOffset;
                        pFloorTile->scale = g_Scale;
                        pFloorTile->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f); // Light gray
                        pFloorTile->bOverrideVertexModelColour = true;
                        pFloorTile->bIsVisible = true;
                        pFloorTile->bDoNotSave = true;
                        g_pMeshesToDraw.push_back(pFloorTile);
                        count++;
                    }

                    // Wall 2   facing 270 , same position .|(right)
                    {
                        cMeshObject* w = new cMeshObject();
                        if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                        else w->meshFileName = wallModels[1];
                        w->position = basePos;
                        if (tile == 'K')w->position.y -= baseOffset;
                        w->orientation = glm::vec3(0.0f, glm::radians(270.0f), 0.0f);
                        w->scale = g_Scale;
                        w->colourRGB = glm::vec3(0.9f);
                        w->bOverrideVertexModelColour = true;
                        w->bIsVisible = true;
                        w->bDoNotSave = true;
                        g_pMeshesToDraw.push_back(w);

                        cMeshObject* pFloorTile = new cMeshObject();
                        pFloorTile->meshFileName = "assets/models/Floors/Floor.ply";
                        pFloorTile->position = position;
                        pFloorTile->position.y += baseOffset;
                        pFloorTile->scale = g_Scale;
                        pFloorTile->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f); // Light gray
                        pFloorTile->bOverrideVertexModelColour = true;
                        pFloorTile->bIsVisible = true;
                        pFloorTile->bDoNotSave = true;
                        g_pMeshesToDraw.push_back(pFloorTile);
                        count++;
                    }

                    // Wall 3 |- Top wall
                    {
                        cMeshObject* w = new cMeshObject();
                        if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                        else w->meshFileName = wallModels[1];
                        w->position = basePos + glm::vec3(0.0f, 0.0f, -baseOffset);
                        if (tile == 'K')w->position.y -= baseOffset;
                        w->orientation = glm::vec3(0.0f, glm::radians(0.0f), 0.0f);
                        w->scale = g_Scale;
                        w->colourRGB = glm::vec3(0.9f);
                        w->bDoNotSave = true;
                        w->colourRGB = glm::vec3(1.0f, 0.0f, 0.0f);
                        w->bOverrideVertexModelColour = true;
                        w->bIsVisible = true;
                        g_pMeshesToDraw.push_back(w);

                        cMeshObject* pFloorTile = new cMeshObject();
                        pFloorTile->meshFileName = "assets/models/Floors/Floor.ply";
                        pFloorTile->position = position;
                        pFloorTile->position.y += baseOffset;
                        pFloorTile->scale = g_Scale;
                        pFloorTile->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f); // Light gray
                        pFloorTile->bOverrideVertexModelColour = true;
                        pFloorTile->bIsVisible = true;
                        pFloorTile->bDoNotSave = true;
                        g_pMeshesToDraw.push_back(pFloorTile);
                        count++;
                    }

                    // Wall 4 Left  |.
                    {
                        cMeshObject* w = new cMeshObject();
                        if (tile == 'O') w->meshFileName = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_01.ply";
                        else w->meshFileName = wallModels[1];
                        w->position = basePos + glm::vec3(-baseOffset, 0.0f, -baseOffset);
                        if (tile == 'K')w->position.y -= baseOffset;
                        w->orientation = glm::vec3(0.0f, glm::radians(90.0f), 0.0f);
                        w->scale = g_Scale;
                        w->colourRGB = glm::vec3(0.9f);
                        w->bOverrideVertexModelColour = true;
                        w->bIsVisible = true;
                        w->bDoNotSave = true;
                        g_pMeshesToDraw.push_back(w);


                        cMeshObject* pFloorTile = new cMeshObject();
                        pFloorTile->meshFileName = "assets/models/Floors/Floor.ply";
                        pFloorTile->position = position;
                        pFloorTile->position.y += baseOffset;
                        pFloorTile->scale = g_Scale;
                        pFloorTile->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f); // Light gray
                        pFloorTile->bOverrideVertexModelColour = true;
                        pFloorTile->bIsVisible = true;
                        pFloorTile->bDoNotSave = true;
                        g_pMeshesToDraw.push_back(pFloorTile);
                        count++;
                    }
                }

            }


        }
    }
}