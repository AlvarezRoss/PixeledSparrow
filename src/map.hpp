#pragma once
#include <math.h>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iostream>
#include "helper.hpp"

#define MAP_LAYERS 6
#define DRAW_LAYERS 4 // This defines the number of layers that will get actually drawn, the rest hold just data objects,collision data...
#define MAP_WIDTH 100
#define MAP_HEIGHT 100
#define TILE_MAP_WIDTH 1024
#define TILE_MAP_HEIGHT 1024
#define TILE_SIZE 16
#define WORLD_WIDTH (MAP_WIDTH*TILE_SIZE)
#define WORLD_HEIGHT (MAP_HEIGHT*TILE_SIZE)
#define TILED_OFFSET 1
#define MAP_PIXEL_COUNT 1600


#define TILE_SIZE 16
#define GROUND_LAYER 0
#define WATER_LAYER 1
#define BUILDING_LAYER 2
#define DECORATION_LAYER 3
#define OBJECT_LAYER 4
#define COLLISION_LAYER 5

#define COLLISION_TILE_ID 76

#define WATER_FIRST_FRAME 542
#define WATER_SECOND_FRAME 543
#define WATER_THIRD_FRAME 544
#define WATER_FOURTH_FRAME 545
#define WATER_STILL 470

#define STONE_TILE 961
#define FARM_SOIL 203
#define FARM_SOIL_WATERED 267

#define SMALL_TREE_BASE_TILE 372
#define SMALL_TREE_STUMP_TILE 352
#define BIG_TREE_BASE_TILE_LEFT 563
#define BIG_TREE_BASE_TILE_RIGHT 564
#define TREE_HEIGHT 2

#define STONE_MID_BASE_TILE 1909
#define STONE_MID_SIZE 2

#define TREE_ANIMATION_FRAMES 4

#define CARROT_STAGE_1 819
#define CARROT_STAGE_2 886 
#define CARROT_STAGE_3_DOWN 1011
#define CARROT_STAGE_3_UP 947 
#define CARROT_STAGE_FINAL_DOWN 1139
#define CARROT_STAGE_FINAL_UP 1075
#define WHEET_STAGE_1 828
#define WHEET_STAGE_2 892
#define WHEET_STAGE_3_DOWN 1020
#define WHEET_STAGE_3_UP 956
#define WHEET_STAGE_FINAL_DOWN 1148
#define WHEET_STAGE_FINAL_UP 1084



enum MAP_OBJECT_STATE
{
    MAP_OBJECT_STATE_STATIC,
    MAP_OBJECT_STATE_WOOBLE,
    MAP_OBJECT_STATE_DESTROYED,
    MAP_OBJECT_STATE_TOTAL,
    MAP_OBJECT_STATE_NONE
};

enum CROP_TYPE
{
    CROP_CARROT,
    CROP_WHEAT,
    CROP_TOTAL,
    CROP_NONE
};

enum CROP_STAGE
{
    STAGE_1,
    STAGE_2,
    STAGE_3,
    STAGE_FINAL,
    STAGE_TOTAL,
    STAGE_NONE
};

enum MAP_OBJECT_TYPE
{
    MAP_OBJECT_TREE_SMALL,
    MAP_OBJECT_TREE_LARGE,
    MAP_OBJECT_HEDGE,
    MAP_OBJECT_ROCK,
    MAP_OBJECT_TOTAL,
    MAP_OBJECT_NONE
};

struct MapObjectAnimationData
{
    float frameWidth = 0.0f;
    float frameHeight = 0.0f;
    int frameCount = 0;
    int frameNumber = 0;
    int currentFrame = 0;
    int frameSpeed = 6;
};

struct MapObject
{
    MAP_OBJECT_TYPE type = MAP_OBJECT_NONE;
    Vector2 originIndex = {0.0f,0.0f}; // Index in the ObjectLayer -- Set the map layer to 0 after loading
    Vector2 mapIndex = {0.0f,0.0f}; // Index of the base tile
    Vector2 textureOrigin = {0.0f,0.0f}; // Only really needed for static objects to set the tile index inside the map texture
    SDL_Texture* texture = nullptr;
    MapObjectAnimationData animationData;
    MAP_OBJECT_STATE state = MAP_OBJECT_STATE_STATIC;
    int Hp = 0;
};

struct Crop
{
    Vector2Int mapIndex;
    std::array<int, 4> tiledIndexes;
    SDL_FRect textureSrc;
    SDL_FRect drawDest;
    int dayTimer;
    int currentDays;
    CROP_TYPE type = CROP_NONE;
    CROP_STAGE stage = STAGE_NONE;
};

struct Map
{
    int map[MAP_LAYERS][MAP_HEIGHT][MAP_WIDTH];
    std::array<MapObject,20> mapObjects;
    std::array<Crop,255> plantedCropsIndex;
    int objectArrayCount = 0;
    const std::string path = "assets/Tiled/PixeledSparrow.tmx";
    const std::string pngPath = "assets/spr_tileset_sunnysideworld_16px.png";
    int numberOfColumns = TILE_MAP_WIDTH/TILE_SIZE;
    SDL_Texture *mapTexture = nullptr;
    int xRiverIndex = 0; // used to find where the big river in the map starts
    int frameCounter = 0; // Used to control water animation
    int waterAnimationSpeed = 10; // Used to control water animation speed change
};

struct AppState;


void DrawMapGrid(AppState& appState);
int InitMap(Map& map, AppState& appState);
int InitMapLayers(std::string& xml, AppState& appState);
void DrawMap(AppState& appState);
void AnimateWater(AppState& appState);
void UpdateTileIndex(AppState& appState, Entity& player);
void SetTileId(Inventory& inventory, Map& map, Entity& player);
void RenderItemInMap(AppState& appState, Entity& entity, Item& item);
int PlaceStructureHandler(Item& item, Map& map, Entity& player);
int PlaceSeedHandler(Item& item, Map& map, Entity& player);
void ApplyTempColor(Map& map, Item& item, Entity& player);
int HandleFencePlacement(Map& map, Item& item, int x, int y);
bool IsFence(Map& map, int x, int y);
bool IsTileOccupied(Map& map, int x, int y, int layer);
void GetPlacementTarget(Map& map, Entity& player);
void UpdateTile(Map& map, Entity& player,AppState& appState);
bool IsFarmTile(Map& map, int x, int y);
void SetMapObject(Map& map, int x, int y, int layer, Graphics& graphics);
void InitMapObjects(Map& map, Graphics& graphics);
void HandleChop(Map& map, Entity& player, AppState& appState);
void MapObjectCleanUpHandler(Map& map, int layer, int x, int y, MAP_OBJECT_TYPE objectType);
void TreeCleanup(Map& map, int layer, int x, int y, MAP_OBJECT_TYPE objectType);
void DrawMapObject(SDL_Renderer& renderer, MapObject& object, Camera& camera);
void AnimateMapObject(SDL_Renderer& renderer, MapObject& object, Camera& camera);
void DrawMapObjectsHandler(Map& map, SDL_Renderer& renderer, Camera& camera);
MapObject* GetMapObject(Map& map, int x, int y);
Vector2 GetTileMapPosition(Map& map, int tileIndex);
int SetCropIndex(Map& map,int x, int y, CROP_TYPE crop);
void SetCropTimer(Crop& crop);
void AdvanceCropTimer(Map& map);
void AdvanceCrop(Map& map, Crop& crop);
void SetCropTiledInexes(Crop& crop);
Crop* GetCropType(Map& map, int x, int y);
void AddCropHandler(Crop* crop, Entity& player, AppState& appState);
void ClearCrop(Crop* crop, Map& map);
void DrawCrops(Map& map, Graphics& graphics, Camera& camera, SDL_Renderer& renderer);