
#include "helper.hpp"
#include "map.hpp"
#include "inventory.hpp"

// The program will quit if this function reutnrs -1
int InitGraphics(AppState& appState)
{
    appState.graphics->playerTexture = IMG_LoadTexture(appState.renderer,"assets/Characters/Premium Charakter Spritesheet.png");
    if (appState.graphics->playerTexture == nullptr) return -1;
    appState.graphics->cowTexture = IMG_LoadTexture(appState.renderer,"assets/Animals/Cow/Brown cow animations.png");
    if (appState.graphics->cowTexture == nullptr) return -1;
    appState.graphics->chickenTexture = IMG_LoadTexture(appState.renderer,"assets/Animals/Chicken/chicken default.png");
    if (appState.graphics->chickenTexture == nullptr) return -1;
    appState.graphics->itemSelector = IMG_LoadTexture(appState.renderer,"assets/Inventory_Light_example_with_slots_2.png");
    if (appState.graphics->itemSelector == nullptr) return -1;
    appState.graphics->inventoryUi = IMG_LoadTexture(appState.renderer,"assets/Setting menu (1).png");
    if (appState.graphics->inventoryUi == nullptr) return -1;
    appState.graphics->selectedUi = IMG_LoadTexture(appState.renderer,"assets/SelectedButton.png");
    if (appState.graphics->selectedUi == nullptr) return -1;
    appState.graphics->inventorySlot = IMG_LoadTexture(appState.renderer,"assets/inventory_example_with_slots.png");
    if (appState.graphics->inventorySlot == nullptr) return -1;
    appState.graphics->mapTexture = IMG_LoadTexture(appState.renderer,"assets/spr_tileset_sunnysideworld_16px.png");
    if (appState.graphics->inventorySlot == nullptr) return -1;
    appState.graphics->smallTreeTexture = IMG_LoadTexture(appState.renderer,"assets/spr_deco_tree_02_strip4.png"); 
    if (appState.graphics->smallTreeTexture == nullptr) return -1;
    appState.graphics->bigTreeTexture = IMG_LoadTexture(appState.renderer, "assets/spr_deco_tree_01_strip4.png");
    if (appState.graphics->bigTreeTexture == nullptr) return -1;
    appState.cursor.texture = appState.graphics->mapTexture; // Cursor is in map texture - Shared resource // Could use shared ptr rather than raw pointers
    appState.graphics->textFont = TTF_OpenFont("build/Roboto-Medium.ttf",12.0f);
    if (appState.graphics->textFont == nullptr) return -1;
    return 0;
}

void SetEntities(AppState& appState)
{
    appState.entities[0].entityType = ENTITY_PLAYER;
    appState.entities[1].entityType = ENTITY_COW;
    for (int i = 2; i < MAX_ENTITIES; i++)
    {
        appState.entities[i].entityType = ENTITY_NONE;
        appState.entities[i].entityState = ENTITY_STATE_UNINITIALIZED;
    }
    
    return;
}
void InitEntities(AppState& appState)
{
    for (int i = 0; i < MAX_ENTITIES; i++)
    {
        switch (appState.entities[i].entityType)
        {
        case ENTITY_PLAYER:
            appState.characterAnimation->row = IDLE_FRONT;
            appState.entities[i].entityState = ENTITY_STATE_IDLE;
            appState.entities[i].entityTexture = appState.graphics->playerTexture;
            appState.entities[i].currentAnimation = appState.characterAnimation.get();
            appState.entities[i].hitBox = {appState.entities[i].x,appState.entities[i].y,TILE_SIZE,TILE_SIZE};
            appState.entities[i].inventory = &appState.inventory;
            break;
        case ENTITY_COW:
            appState.entities[i].entityState = ENTITY_STATE_IDLE;
            appState.entities[i].entityTexture = appState.graphics->cowTexture;
            break;
        default:
            break;
        }
    }
}

void RenderEntity(Entity& entity, SDL_Renderer& renderer, float drawX, float drawY)
{
    SDL_FRect srcRect = entity.currentAnimation->frameRect;
    srcRect.y = entity.currentAnimation->frameHeight * entity.currentAnimation->row;
    drawX -= SPRITE_SIZE/2.0f;
    drawY -= SPRITE_SIZE/2.0f;
    SDL_FRect destRect = {
        drawX,
        drawY,
        entity.currentAnimation->frameWidth,
        entity.currentAnimation->frameHeight
    };
    if (!SDL_RenderTexture(&renderer,entity.entityTexture,&srcRect,&destRect))
    {
        SDL_Log("Could not render entity: %s",SDL_GetError());
    }
    return;
}

void RenderCursor(SDL_Renderer& renderer, Cursor& cursor, Map& map, Camera& camera)
{
    float tileX = CURSOR_TILE % map.numberOfColumns;
    float tileY = CURSOR_TILE / map.numberOfColumns;
    
    SDL_FRect src = {tileX * TILE_SIZE,tileY * TILE_SIZE,TILE_SIZE,TILE_SIZE};
    SDL_GetMouseState(&cursor.position.x,&cursor.position.y);
    SDL_FRect dest = {cursor.position.x, cursor.position.y,TILE_SIZE,TILE_SIZE};
    if (!SDL_RenderTexture(&renderer,cursor.texture,&src,&dest))
    {
        SDL_Log("Could not render cursor: %s",SDL_GetError());
    }
}

void PlayerMovement(Entity& player, AppState& appState)
{
    // keyStates is an array of booleans index by SDL_ScanCode which represent the keys true if pressed false if not
    const bool* keyStates = SDL_GetKeyboardState(nullptr);
    
    if (keyStates == nullptr) return;
    if (!keyStates) return;

    if (keyStates[SDL_SCANCODE_W])
    {
        player.speedY = -1;
        player.playerDirection = BACK;
    } 
    else if(keyStates[SDL_SCANCODE_S])
    {
        player.speedY = 1;
        player.playerDirection = FRONT;
    } 

    if (keyStates[SDL_SCANCODE_A])
    {
        player.speedX = -1;
        player.playerDirection = LEFT;
    } 
    else if (keyStates[SDL_SCANCODE_D])
    {
        player.speedX = 1;
        player.playerDirection = RIGHT;
    }

    if (player.x < 0 && player.speedX == -1) player.speedX = 0;
    if (player.y < 0 && player.speedY == -1) player.speedY = 0;
    if (player.x > WORLD_WIDTH && player.speedX == 1) player.speedX = 0;
    if (player.y > WORLD_HEIGHT && player.speedY == 1) player.speedY = 0;

}

void HandleCollisionDetection(Entity& entity, Map& map)
{
    // The function checks the 8 tiles around the player have a value different of 0 in the collision layer
    // if the value of that tile is not 0 then checks if there is a collision
    const int tileNumber = 3;
    for (int y = -1; y < tileNumber; y++)
    {
        for (int x = -1; x < tileNumber; x++)
        {
            int tileY = entity.tilemapIndex.y + y;
            int tileX = entity.tilemapIndex.x + x;
            //if (tileX == entity.tilemapIndex.x && tileY == entity.tilemapIndex.y) continue;
            if (map.map[COLLISION_LAYER][tileY][tileX] != COLLISION_TILE_ID + TILED_OFFSET) continue;
            EntityCollision(entity,tileX,tileY);
        }
    }
}

void EntityCollision(Entity& entity, int tileX, int tileY)
{
    float tileSize = 16.0f;
    SDL_FRect mapTileRect = {
        static_cast<float>(tileX) * TILE_SIZE,
        static_cast<float>(tileY) * TILE_SIZE,
        tileSize,
        tileSize
    };
    SDL_FRect collisionBox;
     if (!SDL_GetRectIntersectionFloat(&entity.hitBox,&mapTileRect,&collisionBox)) return;
    CollisionMovement(entity,collisionBox);
}
// Handles moving the entity otuside of the collision box when a collision is detected
void CollisionMovement(Entity& entity, SDL_FRect& collisionBox)
{
    
    bool lateralCollision = false;
    if (collisionBox.h > collisionBox.w) lateralCollision = true;
    if (lateralCollision)
    {
        
        if (entity.hitBox.x < collisionBox.x) entity.x = entity.x - collisionBox.w;
        else entity.x = entity.x + collisionBox.w;
        return;
    }

    if (entity.hitBox.y >= collisionBox.y) entity.y = entity.y + collisionBox.h;
    else entity.y = entity.y - collisionBox.h;
}

void UpdateEntityPosition(Entity& entity)
{
    entity.x += entity.speedX;
    entity.y += entity.speedY;
    entity.hitBox.x = entity.x + FRAME_TO_CHARACTER_OFFSET;
    entity.hitBox.y = entity.y + FRAME_TO_CHARACTER_OFFSET;

    entity.speedX = 0.0f;
    entity.speedY = 0.0f;
}
void UpdateEntityState(AppState& appState, Entity& entity)
{
    if (entity.entityType == ENTITY_PLAYER)
    {
        HandlePlayerState(appState, entity);
        return;
    }
    if (entity.speedX != 0.0f || entity.speedY != 0.0f)
    {
        entity.entityState = ENTITY_STATE_WALKING;
        return;
    }
    entity.entityState = ENTITY_STATE_IDLE;    
}

void UpdateCameraPosition(Entity& player, Camera& camera)
{
    camera.Position.x = player.x + player.currentAnimation->frameWidth / 2.0f - camera.width/2.0f;
    camera.Position.y = player.y + player.currentAnimation->frameHeight / 2.0f - camera.height/2.0f;
    // Camera boundries
    
    if (camera.Position.x < 0) camera.Position.x = 0;
    if (camera.Position.y < 0) camera.Position.y = 0;

    if (camera.Position.x + camera.width > WORLD_WIDTH) camera.Position.x = WORLD_WIDTH - camera.width;
    if (camera.Position.y + camera.height > WORLD_HEIGHT) camera.Position.y = WORLD_HEIGHT - camera.height;
}

void WorldToScreen(Camera& camera, float entityWorldX, float entityWorldY, float& drawX, float& drawY)
{
    drawX = entityWorldX - camera.Position.x;
    drawY = entityWorldY - camera.Position.y;
}
// Moved the input handler call from this function to the app event function in main to prevent double inputs
void HandlePlayerState(AppState& appState, Entity& player)
{   
    if (player.speedX != 0 || player.speedY != 0)
    {
        player.entityState = ENTITY_STATE_WALKING;
        return; 
    }
    if (appState.mouseButton != SDL_BUTTON_LMASK)
    {
        player.entityState = ENTITY_STATE_IDLE;
    }
}

void InputHandler(AppState& appState, Entity& player, Inventory& inventory)
{
    if (inventory.itemInUse == nullptr) return;
    if (inventory.itemInUse->itemType == TOOL) HandlePlayerAction(appState.inventory, player);
    else PlaceItem(*appState.map, player, inventory);
}

void HandlePlayerAction(Inventory& inventory, Entity& player)
{
    if (player.playerMenuState != MENU_NONE) return;
    if (inventory.itemInUse == nullptr) return;
    if (inventory.open) return;
    switch (inventory.itemInUse->name)
    {
    case ITEM_AXE:
        player.entityState = ENTITY_STATE_CHOPPING;
        break;
    case ITEM_HOE:
        player.entityState = ENTITY_STATE_FARMING;
        break;
    case ITEM_WATERCAN:
        player.entityState = ENTITY_STATE_WATERING;
        break;
    default:
        break;
    }
}

void PlaceItem (Map& map, Entity& player, Inventory& inventory)
{
    if (inventory.itemInUse == nullptr) return;
    int result = - 1; // Used to check the result of the placement function call and if succesfull (0) it removes the item from the inventory
    switch (inventory.itemInUse->itemType)
    {
    case STRUCTURE:
        result = PlaceStructureHandler(*inventory.itemInUse,map,player);
        break;
    case SEED:
        result = PlaceSeedHandler(*inventory.itemInUse,map,player);
        break;
    default:
        break;
    }
    
    if (result == 0)
    {
        ItemToRemove* slot = GetItemToRemoveSlot(inventory);
        if (slot == nullptr) return;
        slot->item = inventory.itemInUse;
        slot->count = 1;
    }
}

Vector2 GetItemWindowPosition(AppState& appState)
{
    Entity* player = &appState.entities[appState.playerIndex];
    if (player == nullptr) return {-1,-1};

    Vector2 InitialPosition = {
                player->x - INVENTORY_SCREEN_OFFSET,
                player->y - appState.graphics->inventorySlot->h
    };

    if (InitialPosition.x < 0)
    {
        const int correction = 200;
        InitialPosition.x = player->x + INVENTORY_SCREEN_OFFSET - correction;
    }
    if (InitialPosition.y < 0) InitialPosition.y = player->y;

    return InitialPosition;
}
void UpdateMenuState(AppState& appState, SDL_Event& event)
{
    Entity* player = &appState.entities[appState.playerIndex];
    if (player == nullptr) return;
    if (event.key.repeat) return;
    const bool* keyStates = SDL_GetKeyboardState(nullptr);
    if (keyStates == nullptr) return; 
    
    switch (event.button.button)
    {
    case SDL_SCANCODE_I:
        if (player->playerMenuState == MENU_NONE) player->playerMenuState = MENU_INVENTORY;
        else if (player->playerMenuState == MENU_INVENTORY) player->playerMenuState = MENU_NONE;
        break;
    case SDL_SCANCODE_C:
        if (player->playerMenuState == MENU_NONE) player->playerMenuState = MENU_CRAFTING;
        else if (player->playerMenuState == MENU_CRAFTING) player->playerMenuState = MENU_NONE;
        break;
    default:
        break;
    } 
}
// The texture is not exaactly needed but maybe in the future I will want to change the actual texture of a button so it stays there :)
void RenderMenuSlot(AppState& appState, InventorySlot& slot, int x, int y, Vector2& initialPosition, SDL_FRect& src, SDL_Texture& texture)
{
    slot.worldX = initialPosition.x + ITEM_SLOT_WIDTH * x;
    slot.worldY = initialPosition.y + ITEM_SLOT_HEIGHT * y;
    
    WorldToScreen(appState.camera,slot.worldX,slot.worldY,slot.drawX,slot.drawY);

    slot.dest = {
        slot.drawX,
        slot.drawY,
        ITEM_SLOT_WIDTH,
        ITEM_SLOT_HEIGHT
    };

    SDL_RenderTexture(appState.renderer,&texture,&src,&slot.dest);
}