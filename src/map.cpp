#include "helper.hpp"
#include "map.hpp"
#include <cmath>

void DrawMapGrid(AppState& appState)
{
    SDL_SetRenderDrawColor(appState.renderer,100,100,100,0);
    SDL_GetMouseState(&appState.cursor.position.x,&appState.cursor.position.y);
    SDL_FPoint mousePoint = {appState.cursor.position.x,appState.cursor.position.y};
    for (int x = 0; x < MAP_WIDTH; x++)
    {
        for (int y = 0; y < MAP_HEIGHT; y++)
        {
            
            float onScreenX;
            float onScreenY;
            WorldToScreen(appState.camera,static_cast<float>(x*TILE_SIZE),static_cast<float>(y*TILE_SIZE),onScreenX,onScreenY);
            SDL_FRect tile = {onScreenX,onScreenY,TILE_SIZE,TILE_SIZE};
        }
    }
    SDL_SetRenderDrawColor(appState.renderer,0,0,0,0);
}

int InitMap(Map& map, AppState& appState)
{
    // We begin by opening the file and beginning a stream
    map.mapTexture = appState.graphics->mapTexture;

    std::ifstream fileStream(map.path);

    if (!fileStream.is_open()) return -1;


    std::stringstream buffer;
    // This copies the contents of the streambuf into the buffer
    buffer << fileStream.rdbuf();
    // converts the stringbuffer into a string
    std::string xmlMap = buffer.str();
    InitMapLayers(xmlMap,appState);

    return 0;


}


int InitMapLayers(std::string& xml, AppState& appState)
{
    size_t startPosition = 0;
    for (int layer = 0; layer < MAP_LAYERS; layer++)
    {
        // Used to find <data.....>
        size_t dataPos = xml.find("<data",startPosition);
        size_t closing = xml.find('>',dataPos);
        // The first value of the map is right after the closing bracket
        startPosition = ++closing;
        size_t endPosition = xml.find('<',startPosition);
        --endPosition;

        std::string layerValues = xml.substr(startPosition,endPosition-startPosition);

        std::stringstream stream(layerValues);
        std::string value;
        int y = 0;
        int x = 0;
        while (std::getline(stream,value,','))
        {
            appState.map->map[layer][y][x] = std::atoi(value.c_str());
            if (layer == WATER_LAYER && appState.map->xRiverIndex == 0 && appState.map->map[layer][y][x] == WATER_FIRST_FRAME + TILED_OFFSET) appState.map->xRiverIndex = x; // finds where the river in the map begins
            ++x;
            if (x == MAP_WIDTH)
            {
                x = 0;
                ++y;
            }
        }        
    }
    InitMapObjects(*appState.map, *appState.graphics);
    return 0;
}

void InitMapObjects(Map& map, Graphics& graphics)
{
    for (int y = 0 ; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (map.map[OBJECT_LAYER][y][x] == 0) continue;
            SetMapObject(map,x,y,static_cast<int>(OBJECT_LAYER), graphics);        
        }
    }
}

void SetMapObject(Map& map, int x, int y, int layer, Graphics& graphics)
{
    
    if (map.mapObjects.size() < map.objectArrayCount) return;
    map.mapObjects[map.objectArrayCount].state = MAP_OBJECT_STATE_STATIC;
    
    switch (map.map[layer][y][x])
    {
    case SMALL_TREE_BASE_TILE + TILED_OFFSET:
        map.mapObjects[map.objectArrayCount].type = MAP_OBJECT_TREE_SMALL;
        map.mapObjects[map.objectArrayCount].originIndex = {static_cast<float>(x),static_cast<float>(y)};
        map.mapObjects[map.objectArrayCount].mapIndex = {static_cast<float>(x),static_cast<float>(y + TREE_HEIGHT)};
        map.mapObjects[map.objectArrayCount].texture = graphics.smallTreeTexture;
        map.mapObjects[map.objectArrayCount].animationData.frameNumber = TREE_ANIMATION_FRAMES;
        map.mapObjects[map.objectArrayCount].animationData.frameWidth = map.mapObjects[map.objectArrayCount].texture->w/map.mapObjects[map.objectArrayCount].animationData.frameNumber;
        map.mapObjects[map.objectArrayCount].animationData.frameHeight = map.mapObjects[map.objectArrayCount].texture->h;
        map.mapObjects[map.objectArrayCount].Hp = 5;
        ++map.objectArrayCount;
        break;
    case BIG_TREE_BASE_TILE_LEFT + TILED_OFFSET:
        map.mapObjects[map.objectArrayCount].type = MAP_OBJECT_TREE_LARGE;
        map.mapObjects[map.objectArrayCount].originIndex = {static_cast<float>(x),static_cast<float>(y)};
        map.mapObjects[map.objectArrayCount].mapIndex = {static_cast<float>(x),static_cast<float>(y + TREE_HEIGHT)};
        map.mapObjects[map.objectArrayCount].texture = graphics.bigTreeTexture;
        map.mapObjects[map.objectArrayCount].animationData.frameNumber = TREE_ANIMATION_FRAMES;
        map.mapObjects[map.objectArrayCount].animationData.frameWidth = map.mapObjects[map.objectArrayCount].texture->w/map.mapObjects[map.objectArrayCount].animationData.frameNumber;
        map.mapObjects[map.objectArrayCount].animationData.frameHeight = map.mapObjects[map.objectArrayCount].texture->h;
        map.mapObjects[map.objectArrayCount].Hp = 5;
        ++map.objectArrayCount;
        break;
    case STONE_MID_BASE_TILE + TILED_OFFSET:
        map.mapObjects[map.objectArrayCount].type = MAP_OBJECT_ROCK;
        map.mapObjects[map.objectArrayCount].originIndex = {static_cast<float>(x),static_cast<float>(y)};
        map.mapObjects[map.objectArrayCount].mapIndex = {static_cast<float>(x),static_cast<float>(y + STONE_MID_SIZE)};
        map.mapObjects[map.objectArrayCount].texture = graphics.mapTexture;
        map.mapObjects[map.objectArrayCount].animationData.frameNumber = 1;
        map.mapObjects[map.objectArrayCount].animationData.frameWidth = TILE_SIZE * STONE_MID_SIZE;
        map.mapObjects[map.objectArrayCount].animationData.frameHeight = TILE_SIZE * STONE_MID_SIZE;
        map.mapObjects[map.objectArrayCount].Hp = 3;
        map.mapObjects[map.objectArrayCount].textureOrigin = GetTileMapPosition(map,STONE_MID_BASE_TILE);
        ++map.objectArrayCount;
        break;
    default:
        map.mapObjects[map.objectArrayCount].type = MAP_OBJECT_NONE;
        ++map.objectArrayCount;
        break;
    }
   map.map[layer][y][x] = 0; // Sets the layer to 0 to prevent double finds in the iteraction with the map
}
// Draw Objects will have their own drawing functions and they will be mostly animated
void DrawMap(AppState& appState)
{
    for (int layer = 0; layer < DRAW_LAYERS; layer ++) // Uses Draw Layers to prevent drawing of data layers
    {
        for (int y = 0; y < MAP_HEIGHT; y++) 
        {
            for (int x = 0; x < MAP_WIDTH ; x++)
            {
                int tile = appState.map->map[layer][y][x];
                if (tile == 0) continue;
                tile -= TILED_OFFSET;
                float tileX = tile % appState.map->numberOfColumns;
                float tileY = tile / appState.map->numberOfColumns;
                SDL_Texture* texture = appState.graphics->mapTexture;
                
                const SDL_FRect src = {
                    tileX * TILE_SIZE,
                    tileY * TILE_SIZE,
                    TILE_SIZE,
                    TILE_SIZE
                };
                // Transforms position to work position
                float worldX = static_cast<float>(x * TILE_SIZE);
                float worldY = static_cast<float>(y * TILE_SIZE);
                float drawX = 0.0f;
                float drawY = 0.0f;
                WorldToScreen(appState.camera,worldX,worldY,drawX,drawY);
                const SDL_FRect dest = {
                    drawX,
                    drawY,
                    TILE_SIZE,
                    TILE_SIZE
                };
               
                SDL_RenderTexture(appState.renderer,texture,&src,&dest);
            }
        }
    }
    DrawMapObjectsHandler(*appState.map,*appState.renderer, appState.camera);
}

void DrawMapObjectsHandler(Map& map, SDL_Renderer& renderer, Camera& camera)
{
    for (int i = 0 ; i < map.objectArrayCount; i++)
    {
        if (map.mapObjects[i].type == MAP_OBJECT_NONE) continue;
        switch (map.mapObjects[i].state)
        {
        case MAP_OBJECT_STATE_STATIC:
            DrawMapObject(renderer,map.mapObjects[i],camera);
            break;
        case MAP_OBJECT_STATE_WOOBLE:
            AnimateMapObject(renderer,map.mapObjects[i],camera);
            break;
        case MAP_OBJECT_STATE_DESTROYED:
            continue;
        default:
            break;
        }
    }
}
// This function will not work with objects that are on the main map texture.... need to rethink
void DrawMapObject(SDL_Renderer& renderer, MapObject& object, Camera& camera)
{
    const SDL_FRect src = {object.textureOrigin.x,object.textureOrigin.y,static_cast<float>(object.animationData.frameWidth),static_cast<float>(object.animationData.frameHeight)};
    float worldX = static_cast<float>(object.originIndex.x * TILE_SIZE);
    float worldY = static_cast<float>(object.originIndex.y * TILE_SIZE);
    float drawX;
    float drawY;
    WorldToScreen(camera,worldX,worldY,drawX,drawY);
    const SDL_FRect dest = {drawX,drawY,static_cast<float>(object.animationData.frameWidth),static_cast<float>(object.animationData.frameHeight)};

    if (!SDL_RenderTexture(&renderer,object.texture,&src,&dest))
    {
        SDL_Log("Could not render map object: %s",SDL_GetError());
    }
    return;
}

void AnimateMapObject(SDL_Renderer& renderer, MapObject& object, Camera& camera)
{
    const int waitTime = 30;
    object.animationData.frameCount ++;
    if (object.animationData.frameCount >= waitTime/object.animationData.frameSpeed)
    {
        object.animationData.currentFrame ++;
        object.animationData.frameCount = 0;
        if (object.animationData.currentFrame >= object.animationData.frameNumber)
        {
            object.animationData.currentFrame = 0;
            object.Hp--;
            object.state = MAP_OBJECT_STATE_STATIC;
        }
    }
    float worldX = static_cast<float>(object.originIndex.x * TILE_SIZE);
    float worldY = static_cast<float>(object.originIndex.y * TILE_SIZE);
    float drawX;
    float drawY;
    const SDL_FRect src = {static_cast<float>(object.animationData.frameWidth*object.animationData.currentFrame),
                            0.0f,
                            static_cast<float>(object.animationData.frameWidth),
                            static_cast<float>(object.texture->h)};


    WorldToScreen(camera,worldX,worldY,drawX,drawY);
    const SDL_FRect dest = {drawX,
                            drawY,
                            static_cast<float>(object.animationData.frameWidth), 
                            static_cast<float>(object.texture->h)};

    SDL_RenderTexture(&renderer,object.texture,&src,&dest);

    return;
}

void AnimateWater(AppState& appState)
{
    const int riverWidth = 4;
    const int animationWait = 60;
    appState.map->frameCounter++;
    if (appState.map->frameCounter < animationWait/appState.map->waterAnimationSpeed) return;
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = appState.map->xRiverIndex ; x < appState.map->xRiverIndex + riverWidth; x++)
        {
            if (appState.map->map[WATER_LAYER][y][x] == WATER_STILL + TILED_OFFSET || appState.map->map[WATER_LAYER][y][x] >= WATER_FOURTH_FRAME + TILED_OFFSET)
            {
                appState.map->map[WATER_LAYER][y][x] = WATER_FIRST_FRAME + TILED_OFFSET;
                continue;
            }
            appState.map->map[WATER_LAYER][y][x]++;
        }
    }
    appState.map->frameCounter = 0;    
}

void UpdateTileIndex(AppState& appState, Entity& player)
{
    player.tilemapIndex.x = std::floor((player.hitBox.x + player.hitBox.w * 0.5f) / TILE_SIZE);
    player.tilemapIndex.y = std::floor((player.hitBox.y + player.hitBox.h * 0.5f) / TILE_SIZE);
 
}

void RenderItemInMap(AppState& appState, Entity& entity, Item& item)
{
    SDL_SetTextureAlphaMod(item.texture,128);
    SDL_FRect src = {
        static_cast<float>(item.tileSetId % appState.map->numberOfColumns * TILE_SIZE),
        static_cast<float>(item.tileSetId / appState.map->numberOfColumns * TILE_SIZE),
        TILE_SIZE,
        TILE_SIZE
    };
    
    Vector2 destPosition{
        static_cast<float>(entity.tilemapIndex.x * TILE_SIZE),
        static_cast<float>(entity.tilemapIndex.y * TILE_SIZE)
    };
    switch (entity.playerDirection)
    {
    case FRONT:
        destPosition.y += TILE_SIZE;
        break;  
    case BACK:
        destPosition.y -= TILE_SIZE;
        break;
    case RIGHT:
        destPosition.x += TILE_SIZE;
        break;
    case LEFT:
        destPosition.x -= TILE_SIZE;
        break;
    default:
        break;
    }
    ApplyTempColor(*appState.map,item,entity);
    float drawX;
    float drawY;
    WorldToScreen(appState.camera,destPosition.x,destPosition.y,drawX,drawY);
    SDL_FRect dest{
        drawX,
        drawY,
        TILE_SIZE,
        TILE_SIZE
    };
    SDL_RenderTexture(appState.renderer,item.texture,&src,&dest);
    // Resets texture alpha and color after rendering it
    SDL_SetTextureAlphaMod(item.texture,255);
    SDL_SetTextureColorMod(item.texture,255,255,255);
}

int PlaceStructureHandler(Item& item, Map& map, Entity& player)
{
    GetPlacementTarget(map,player);
    if (IsTileOccupied(map,player.placementTarget.x,player.placementTarget.y,BUILDING_LAYER)) return -1;
    map.map[BUILDING_LAYER][static_cast<int>(player.placementTarget.y)][static_cast<int>(player.placementTarget.x)] = item.tileSetId + TILED_OFFSET;
    int result = 0;
    switch (item.name)
    {
    case ITEM_FENCE:
        result = HandleFencePlacement(map,item,player.placementTarget.x,player.placementTarget.y);
        break;
    default:
        return -1;
    }
    // Sets collision layer
    if (result != 0) return -1;
    map.map[COLLISION_LAYER][static_cast<int>(player.placementTarget.y)][static_cast<int>(player.placementTarget.x)] = COLLISION_TILE_ID + TILED_OFFSET;
    return result;
}

int PlaceSeedHandler(Item& item, Map& map, Entity& player)
{
    GetPlacementTarget(map,player);
    if (IsTileOccupied(map,player.placementTarget.x,player.placementTarget.y,DECORATION_LAYER)) return -1;
    if (!IsFarmTile(map,player.placementTarget.x,player.placementTarget.y)) return -1;
    switch (item.name)
    {
    case ITEM_CARROT_SEED:
        //map.map[DECORATION_LAYER][static_cast<int>(player.placementTarget.y)][static_cast<int>(player.placementTarget.x)] = CARROT_STAGE_1 + TILED_OFFSET;
        return SetCropIndex(map,player.placementTarget.x,player.placementTarget.y,CROP_CARROT);
    case ITEM_WHEAT_SEED:
        return SetCropIndex(map,player.placementTarget.x,player.placementTarget.y,CROP_WHEAT);
    default:
        return -1;
    }
}

void ApplyTempColor(Map& map, Item& item, Entity& player)
{
    if (IsTileOccupied(map,player.placementTarget.x,player.placementTarget.y,BUILDING_LAYER)) SDL_SetTextureColorMod(item.texture,139,139,34);
    else SDL_SetTextureColorMod(item.texture,34,139,34);
}
// returns 0 if the placement was completed. It gets checked to call the RemoveItem from inventory function
int HandleFencePlacement(Map& map, Item& item, int x, int y)
{
    const int north = 2;
    const int south = 4;
    const int east = 7;
    const int west = 8;
    int tally = 0;
    if (map.map[BUILDING_LAYER][y-1][x] != 0 && IsFence(map,x,y-1)) tally += north;
    if (map.map[BUILDING_LAYER][y+1][x] != 0 && IsFence(map,x,y+1)) tally += south;
    if (map.map[BUILDING_LAYER][y][x+1] != 0 && IsFence(map,x+1,y)) tally += west;
    if (map.map[BUILDING_LAYER][y][x-1] != 0 && IsFence(map,x-1,y)) tally += east;
    switch (tally)
    {
    case 21 : 
        if (map.map[BUILDING_LAYER][y][x] == FENCE_CENTRE + TILED_OFFSET) return 0; 
        map.map[BUILDING_LAYER][y][x] = FENCE_CENTRE + TILED_OFFSET;
        HandleFencePlacement(map,item,x+1,y);
        HandleFencePlacement(map,item,x-1,y);
        HandleFencePlacement(map,item,x,y+1);
        HandleFencePlacement(map,item,x,y-1);
        break;
    case 2:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_UP + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_UP + TILED_OFFSET;
        HandleFencePlacement(map,item,x,y-1);
        break;
    case 4:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_DOWN + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_DOWN + TILED_OFFSET;
        HandleFencePlacement(map,item,x,y+1);
        break;
    case 7:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_LEFT + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_LEFT + TILED_OFFSET;
        HandleFencePlacement(map,item,x-1,y);
        break;
    case 8:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_RIGHT + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_RIGHT + TILED_OFFSET;
        HandleFencePlacement(map,item,x+1,y);
        break;
    case 6:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_VERTICAL_ID + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_VERTICAL_ID + TILED_OFFSET;
        HandleFencePlacement(map,item,x,y+1);
        HandleFencePlacement(map,item,x,y-1);
        break;
    case 9:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_CORNER_RIGHT_DOWN_ID + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_CORNER_RIGHT_DOWN_ID + TILED_OFFSET;
        HandleFencePlacement(map,item,x,y-1);
        HandleFencePlacement(map,item,x-1,y);
        break;
    case 10:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_CORNER_LEFT_DOWN_ID + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_CORNER_LEFT_DOWN_ID + TILED_OFFSET;
        HandleFencePlacement(map,item,x,y-1);
        HandleFencePlacement(map,item,x+1,y);
        break;
    case 11:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_CORNER_RIGHT_UP_ID + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_CORNER_RIGHT_UP_ID + TILED_OFFSET;
        HandleFencePlacement(map,item,x-1,y);
        HandleFencePlacement(map,item,x,y+1);
        break;
    case 12:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_CORNER_LEFT_UP_ID + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_CORNER_LEFT_UP_ID + TILED_OFFSET;
        HandleFencePlacement(map,item,x,y+1);
        HandleFencePlacement(map,item,x+1,y);
        break;
    case 15:
        if (map.map[BUILDING_LAYER][y][x] == FENCE_HORIZONTAL_ID + TILED_OFFSET) return 0;
        map.map[BUILDING_LAYER][y][x] = FENCE_HORIZONTAL_ID + TILED_OFFSET;
        HandleFencePlacement(map,item,x+1,y);
        HandleFencePlacement(map,item,x-1,y);
        break;
    case 0:
        return 0;
    default:
        return -1;
    }

    return 0;
}

bool IsFence(Map& map, int x, int y)
{
    int tile = map.map[BUILDING_LAYER][y][x];

    switch (tile - TILED_OFFSET)
    {
    case FENCE_BASE_ID:
    case FENCE_CENTRE:
    case FENCE_CORNER_LEFT_DOWN_ID:
    case FENCE_CORNER_LEFT_UP_ID:
    case FENCE_CORNER_RIGHT_DOWN_ID:
    case FENCE_CORNER_RIGHT_UP_ID:
    case FENCE_HORIZONTAL_ID:
    case FENCE_DOWN:
    case FENCE_LEFT:
    case FENCE_UP:
    case FENCE_RIGHT:
    case FENCE_VERTICAL_ID:
    case 0:
        return true;
    default:
        return false;
    }
}

bool IsTileOccupied(Map& map, int x, int y, int layer)
{
    if (layer < 0 || layer > MAP_LAYERS) return true;
    if (x < 0 || x > MAP_WIDTH) return true;
    if (y < 0 || y > MAP_HEIGHT) return true;

    if (map.map[layer][y][x] != 0) return true;
    return false;
}

bool IsFarmTile(Map& map, int x, int y)
{
    if (x < 0 || x > MAP_WIDTH) return false;
    if (y < 0 || y > MAP_HEIGHT) return false;

    if(map.map[GROUND_LAYER][y][x] == FARM_SOIL + TILED_OFFSET || map.map[GROUND_LAYER][y][x] == FARM_SOIL_WATERED + TILED_OFFSET) return true;

    return false;
}

void GetPlacementTarget(Map& map, Entity& player)
{
   switch (player.playerDirection)
    {
    case FRONT:
        if (player.tilemapIndex.y + 1 > MAP_HEIGHT) player.placementTarget = {player.tilemapIndex.x,player.tilemapIndex.y};
        else player.placementTarget = {player.tilemapIndex.x,player.tilemapIndex.y + 1};
        break;
    case BACK:
        if (player.tilemapIndex.y - 1 < 0) player.placementTarget = {player.tilemapIndex.x,player.tilemapIndex.y};
        else player.placementTarget = {player.tilemapIndex.x,player.tilemapIndex.y - 1};
        break;
    case LEFT:
        if (player.tilemapIndex.x - 1 < 0) player.placementTarget = {player.tilemapIndex.x,player.tilemapIndex.y};
        else player.placementTarget = {player.tilemapIndex.x - 1,player.tilemapIndex.y};
        break;
    case RIGHT:
        if (player.tilemapIndex.x + 1 > MAP_WIDTH) player.placementTarget = {player.tilemapIndex.x,player.tilemapIndex.y};
        else player.placementTarget = {player.tilemapIndex.x + 1,player.tilemapIndex.y};
        break;
    default:
        player.placementTarget = {player.tilemapIndex.x,player.tilemapIndex.y};
        break;
    }
}
// Function to be called form player animation end
void UpdateTile(Map& map, Entity& player, AppState& appState)
{
    Crop* cropType = nullptr;
    GetPlacementTarget(map,player);
    switch (player.entityState)
    {
    case ENTITY_STATE_FARMING: // Stone cannt be turned to a farm tile -- we need to check if there is a crop already there 
        if(map.map[GROUND_LAYER][static_cast<int>(player.placementTarget.y)][static_cast<int>(player.placementTarget.x)] == STONE_TILE + TILED_OFFSET) return;
        cropType = GetCropType(map,static_cast<int>(player.placementTarget.x),static_cast<int>(player.placementTarget.y));
        if (cropType != nullptr) {
            AddCropHandler(cropType, player, appState);
            return;
        }
        map.map[GROUND_LAYER][static_cast<int>(player.placementTarget.y)][static_cast<int>(player.placementTarget.x)] = FARM_SOIL + TILED_OFFSET;
        break;
    case ENTITY_STATE_WATERING:
        if(map.map[GROUND_LAYER][static_cast<int>(player.placementTarget.y)][static_cast<int>(player.placementTarget.x)] != FARM_SOIL + TILED_OFFSET) return;
        map.map[GROUND_LAYER][static_cast<int>(player.placementTarget.y)][static_cast<int>(player.placementTarget.x)] = FARM_SOIL_WATERED + TILED_OFFSET;
        break;
    case ENTITY_STATE_CHOPPING:
        HandleChop(map,player,appState);
        break;
    default:
        return;
    }
}

void HandleChop(Map& map, Entity& player, AppState& appState)
{
    Vector2Int tilePosition = {static_cast<int>(player.placementTarget.x),static_cast<int>(player.placementTarget.y)};
    MapObject* target = GetMapObject(map,tilePosition.x,tilePosition.y);
    if (target == nullptr)
    {
        tilePosition = {static_cast<int>(player.tilemapIndex.x),static_cast<int>(player.tilemapIndex.y)};
        target = GetMapObject(map,tilePosition.x,tilePosition.y);
    }
    if (target == nullptr) return;
    if (target->state == MAP_OBJECT_STATE_DESTROYED) return;
    if (target->Hp <= 0) 
    {
        target->state = MAP_OBJECT_STATE_DESTROYED;
        Item* item = GetItemByName(ITEM_WOOD,appState);
        if (item == nullptr) return;
        AddItemToInventoryHandler(item,5,*player.inventory,appState);
        MapObjectCleanUpHandler(map,DECORATION_LAYER,target->mapIndex.x,target->mapIndex.y,target->type);
        return;
    }
    target->state = MAP_OBJECT_STATE_WOOBLE; 
    
}


void MapObjectCleanUpHandler(Map& map, int layer, int x, int y, MAP_OBJECT_TYPE objectType)
{
    switch (objectType)
    {
    case MAP_OBJECT_TREE_SMALL:
    case MAP_OBJECT_TREE_LARGE:
        map.map[layer][y][x] = SMALL_TREE_STUMP_TILE + TILED_OFFSET;
        break;
    default:
        break;
    }
}

void TreeCleanup(Map& map, int layer, int x, int y, MAP_OBJECT_TYPE objectType)
{
    if (objectType != MAP_OBJECT_TREE_SMALL && objectType != MAP_OBJECT_TREE_LARGE) return;
    
    if (objectType == MAP_OBJECT_TREE_LARGE && map.map[layer][y][x] == BIG_TREE_BASE_TILE_RIGHT + TILED_OFFSET) x--;
    
    for (int i = 0 ; i < TREE_HEIGHT; i++)
    {
        map.map[layer][y-i][x] = 0;
        if (objectType == MAP_OBJECT_TREE_LARGE) map.map[layer][y-i][x+1] = 0;
    }
    map.map[layer][y][x] = SMALL_TREE_STUMP_TILE + TILED_OFFSET;
    return;
}

MapObject* GetMapObject(Map& map, int x, int y)
{
    for (int i = 0 ; i < map.objectArrayCount; i++)
    {
        if (map.mapObjects[i].mapIndex.x == x && map.mapObjects[i].mapIndex.y == y) return &map.mapObjects[i];
    }

    return nullptr;
}

Vector2 GetTileMapPosition(Map& map, int tileIndex)
{
    Vector2 tile = {
        static_cast<float>(tileIndex % map.numberOfColumns * TILE_SIZE),
        static_cast<float>(tileIndex / map.numberOfColumns * TILE_SIZE)
    };

    return tile;
}
// Function use to keep track of where all the crops are since they will be updated
int SetCropIndex(Map& map,int x, int y, CROP_TYPE crop)
{
    int arrLen = map.plantedCropsIndex.size();
    for (int i = 0; i < arrLen; i++)
    {
        if (map.plantedCropsIndex[i].mapIndex.x == x && map.plantedCropsIndex[i].mapIndex.y == y) return -1;
        if (map.plantedCropsIndex[i].type != CROP_NONE) continue;
        map.plantedCropsIndex[i].mapIndex.x = x;
        map.plantedCropsIndex[i].mapIndex.y = y;
        map.plantedCropsIndex[i].type = crop;
        map.plantedCropsIndex[i].stage = STAGE_1;
        SetCropTimer(map.plantedCropsIndex[i]);
        SetCropTiledInexes(map.plantedCropsIndex[i]);
        return 0;
    }
    return -1;
}

void SetCropTimer(Crop& crop)
{
    switch (crop.type)
    {
    case CROP_CARROT:
        crop.dayTimer = 2;
        crop.currentDays = 0;
        break;
    case CROP_WHEAT:
        crop.dayTimer = 4;
        crop.currentDays = 0;
        break;
    default:
        break;
    }
}

void SetCropTiledInexes(Crop& crop)
{
    switch (crop.type)
    {
    case CROP_CARROT:
        crop.tiledIndexes[0] = CARROT_STAGE_1;
        crop.tiledIndexes[1] = CARROT_STAGE_2;
        crop.tiledIndexes[2] = CARROT_STAGE_3_UP;
        crop.tiledIndexes[3] = CARROT_STAGE_FINAL_UP;
        break;
    case CROP_WHEAT:
        crop.tiledIndexes[0] = WHEET_STAGE_1;
        crop.tiledIndexes[1] = WHEET_STAGE_2;
        crop.tiledIndexes[2] = WHEET_STAGE_3_UP;
        crop.tiledIndexes[3] = WHEET_STAGE_FINAL_UP;
        break;
    default:
        break;
    }
}

void AdvanceCropTimer(Map& map)
{
    int arrLen = map.plantedCropsIndex.size();
    for (int i = 0; i < arrLen; i++)
    {
        if (map.plantedCropsIndex[i].type == CROP_NONE) continue;
        map.plantedCropsIndex[i].currentDays ++;
        if (map.plantedCropsIndex[i].currentDays >= map.plantedCropsIndex[i].dayTimer) AdvanceCrop(map, map.plantedCropsIndex[i]);
    }
}

void AdvanceCrop(Map& map, Crop& crop)
{
    if (crop.stage == STAGE_FINAL) return;
    crop.stage = static_cast<CROP_STAGE>(static_cast<int>(crop.stage) + 1);
    crop.currentDays = 0;
}

Crop* GetCropType(Map& map, int x, int y)
{
    int arrLen = map.plantedCropsIndex.size();

    for (int i = 0; i < arrLen; i++)
    {
        if (map.plantedCropsIndex[i].type == CROP_NONE) continue;
        if (map.plantedCropsIndex[i].mapIndex.x == x && map.plantedCropsIndex[i].mapIndex.y == y) return &map.plantedCropsIndex[i]; 
    }

    return nullptr;
}

void AddCropHandler(Crop* crop, Entity& player, AppState& appState)
{
    if (crop == nullptr) return;
    Item* item = nullptr;
    int count = 1;
    switch (crop->type)
    {
    case CROP_CARROT:
        item = GetItemByName(ITEM_CARROT,appState);
        count = 3;
        break;
    default:
        break;
    }
    if (item == nullptr) return;
    AddItemToInventoryHandler(item, count,*player.inventory,appState);
    ClearCrop(crop, *appState.map);
}


void ClearCrop(Crop* crop, Map& map)
{
    if (crop == nullptr) return;
    std::cout<<"here";
    crop->type = CROP_NONE;
    crop->mapIndex.x = 0;
    crop->mapIndex.y = 0;
}


void DrawCrops(Map& map, Graphics& graphics, Camera& camera, SDL_Renderer& renderer)
{
    int arrLen = map.plantedCropsIndex.size();
    
    for (int i = 0; i < arrLen; i++)
    {
        
        Crop* crop = &map.plantedCropsIndex[i]; // Pointer as handler since it is handy :)
        if (crop == nullptr || crop->type == CROP_NONE) continue;
        int tileHeight = TILE_SIZE; 
        float worldX = crop->mapIndex.x * TILE_SIZE;
        float worldY = crop->mapIndex.y * TILE_SIZE;  
        if (static_cast<int>(crop->stage) > static_cast<int>(CROP_STAGE::STAGE_2)) // Done to addjust for the latter stages of the crop that have a height of 32 pxls
        {
            tileHeight *= 2;
            worldY -= TILE_SIZE;
        } 

        crop->textureSrc = {
            static_cast<float>(crop->tiledIndexes[static_cast<int>(crop->stage)] % map.numberOfColumns * TILE_SIZE),
            static_cast<float>(crop->tiledIndexes[static_cast<int>(crop->stage)] / map.numberOfColumns * TILE_SIZE),
            TILE_SIZE,
            static_cast<float>(tileHeight)
        };

        
        float drawX;
        float drawY;
        WorldToScreen(camera,worldX,worldY,drawX,drawY);
        crop->drawDest = {
            drawX,
            drawY,
            TILE_SIZE,
            static_cast<float>(tileHeight)
        };
        if (!SDL_RenderTexture(&renderer,graphics.mapTexture,&crop->textureSrc,&crop->drawDest))
        {
            SDL_Log("Error rendering crop texture: %s", SDL_GetError());
        }
    }
    return;
}