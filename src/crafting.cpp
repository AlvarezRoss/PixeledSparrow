#include "helper.hpp"
#include "items.hpp"
#include "map.hpp"
#include "inventory.hpp"
#include "crafting.hpp"


void InitCraftingRecepies(AppState& appState)
{
    appState.craftingRecepies[0].target.slot.item = &appState.gameItems[ITEM_FENCE];
    appState.craftingRecepies[0].target.count = 1;
    appState.craftingRecepies[0].source[0].slot.item = &appState.gameItems[ITEM_WOOD];
    appState.craftingRecepies[0].source[0].count = 2;
    appState.craftingRecepies[0].targetSlotTexture = appState.graphics->inventorySlot;
    appState.craftingRecepies[0].targetSlotTexturePosition = FIRST_ITEM_SLOT_POSITION;
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[0].source[0].slot,*appState.craftingRecepies[0].source[0].slot.item,appState.craftingRecepies[0].source[0].count);




    appState.craftingRecepies[1].target.slot.item = &appState.gameItems[ITEM_AXE];
    appState.craftingRecepies[1].target.count = 1;
    appState.craftingRecepies[1].source[0].slot.item = &appState.gameItems[ITEM_WOOD];
    appState.craftingRecepies[1].source[0].count = 1;
    appState.craftingRecepies[1].source[1].slot.item = &appState.gameItems[ITEM_STONE];
    appState.craftingRecepies[1].source[1].count = 1;
    appState.craftingRecepies[1].targetSlotTexture = appState.graphics->inventorySlot;
    appState.craftingRecepies[1].targetSlotTexturePosition = FIRST_ITEM_SLOT_POSITION;
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[1].source[0].slot,*appState.craftingRecepies[1].source[0].slot.item,appState.craftingRecepies[1].source[0].count);
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[1].source[1].slot,*appState.craftingRecepies[1].source[1].slot.item,appState.craftingRecepies[1].source[1].count);


    appState.craftingRecepies[2].target.slot.item = &appState.gameItems[ITEM_HOE];
    appState.craftingRecepies[2].target.count = 1;
    appState.craftingRecepies[2].source[0].slot.item = &appState.gameItems[ITEM_WOOD];
    appState.craftingRecepies[2].source[0].count = 2;
    appState.craftingRecepies[2].source[1].slot.item = &appState.gameItems[ITEM_STONE];
    appState.craftingRecepies[2].source[1].count = 1;
    appState.craftingRecepies[2].targetSlotTexture = appState.graphics->inventorySlot;
    appState.craftingRecepies[2].targetSlotTexturePosition = FIRST_ITEM_SLOT_POSITION;
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[2].source[0].slot,*appState.craftingRecepies[2].source[0].slot.item,appState.craftingRecepies[2].source[0].count);
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[2].source[1].slot,*appState.craftingRecepies[2].source[1].slot.item,appState.craftingRecepies[2].source[1].count);

    

    appState.craftingRecepies[3].target.slot.item = &appState.gameItems[ITEM_WATERCAN];
    appState.craftingRecepies[3].target.count = 1;
    appState.craftingRecepies[3].source[0].slot.item = &appState.gameItems[ITEM_WOOD];
    appState.craftingRecepies[3].source[0].count = 1;
    appState.craftingRecepies[3].source[1].slot.item = &appState.gameItems[ITEM_STONE];
    appState.craftingRecepies[3].source[1].count = 3;
    appState.craftingRecepies[3].targetSlotTexture = appState.graphics->inventorySlot;
    appState.craftingRecepies[3].targetSlotTexturePosition = FIRST_ITEM_SLOT_POSITION;
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[3].source[0].slot,*appState.craftingRecepies[3].source[0].slot.item,appState.craftingRecepies[3].source[0].count);
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[3].source[1].slot,*appState.craftingRecepies[3].source[1].slot.item,appState.craftingRecepies[3].source[1].count);
}

void RenderCraftingMenu(AppState& appState)
{
    const float separation = 50.0f;
    for (int i = 0; i < GAME_RECEPIES; i++)
    {
        Vector2 initPosition = GetItemWindowPosition(appState);
        int requireItemCount = GetRecepyRequiredItemCount(appState.craftingRecepies[i]);
        SDL_FRect src = {
            ITEM_SLOT_X,
            ITEM_SLOT_Y,
            ITEM_SLOT_WIDTH,
            ITEM_SLOT_HEIGHT
        };
        if (appState.craftingRecepies[i].targetSlotTexturePosition == SECOND_ITEM_SLOT_POSITION)
        {
            src.x = ITEM_SLOT_X + ITEM_SLOT_WIDTH * SECOND_ITEM_SLOT_POSITION + SELECTED_BUTTON_OFFSET;
        }
        
        DrawSourceSlots(appState,appState.craftingRecepies[i],initPosition,src,0,i);
        DrawTargetSlot(appState,appState.craftingRecepies[i],initPosition,src,requireItemCount,i);
    }
}

void DrawSourceSlots(AppState& appState,CraftingRecepy& recepy, Vector2& initPosition, SDL_FRect& src, int x, int y)
{
    int count = recepy.source.size();

    for (int i = 0; i < count; i++)
    {
        if (recepy.source[i].slot.item == nullptr) continue;

        RenderMenuSlot(appState,recepy.source[i].slot,x + i,y,initPosition,src,*appState.graphics->inventorySlot);
        RenderInventoryItems(appState,recepy.source[i].slot.dest,recepy.source[i].slot.item,recepy.source[i].slot);
        RenderItemCount(recepy.source[i].slot,recepy.source[i].count,*appState.renderer,recepy.source[i].slot.dest);
    }
}

void DrawTargetSlot(AppState& appState, CraftingRecepy& recepy, Vector2& initPosition, SDL_FRect& src, int x, int y)
{
    RenderMenuSlot(appState,recepy.target.slot,x,y,initPosition,src,*appState.graphics->inventorySlot);
    RenderInventoryItems(appState,recepy.target.slot.dest,recepy.target.slot.item,recepy.target.slot);
    RenderItemCount(recepy.target.slot,recepy.target.count,*appState.renderer,recepy.target.slot.dest);
}


void CraftingHandler(AppState& appState, SDL_Event& event)
{
    SDL_GetMouseState(&appState.cursor.position.x,&appState.cursor.position.y);
    const SDL_FPoint mousePoint = {appState.cursor.position.x, appState.cursor.position.y};
    if (appState.mouseButton != SDL_BUTTON_LMASK) return;

    for (int i = 0; i < GAME_RECEPIES; i++)
    {
        if (SDL_PointInRectFloat(&mousePoint,&appState.craftingRecepies[i].target.slot.dest))
        {
            HandleCraftingCost(appState.inventory,appState.craftingRecepies[i],*appState.renderer, appState);
            break;
        }
    }
}
// The arrow we have for now is far too small, we can leave the function as it is and then just substitute the texture
void DrawArrow(AppState& appState, int x, int y, Vector2& initialPosition)
{
    Vector2 tile = GetTileMapPosition(*appState.map,ARROW_TILE_INDEX);
    const float tileSize = 16.0f; 
    SDL_FRect src = {
        tile.x,
        tile.y,
        tileSize,
        tileSize
    };
    float worldX = x * ITEM_SLOT_WIDTH  + initialPosition.x;
    float worldY = y * ITEM_SLOT_HEIGHT * 1.5f + initialPosition.y;
    float drawX;
    float drawY;
    WorldToScreen(appState.camera,worldX,worldY,drawX,drawY);
    SDL_FRect dest {
        static_cast<float>(drawX),
        static_cast<float>(drawY),
        tileSize,
        tileSize
    };
    if (!SDL_RenderTexture(appState.renderer,appState.graphics->mapTexture,&src,&dest))
    {
        SDL_Log("Could not render arrow sprite: %s",SDL_GetError());
    }
}

void HandleCraftingCost(Inventory& inventory, CraftingRecepy& recepy, SDL_Renderer& renderer,AppState& appState)
{
    for (int i = 0; i < 2; i++)
    {
        if (recepy.source[i].slot.item == nullptr) continue;
        Item* item = CheckEnoughItems(inventory,*recepy.source[i].slot.item,recepy.source[i].count);
        if (item == nullptr) return;
        inventory.itemsToRemove[i].item = item; // Sets the item pointer so that it gets removed when the event SDL handler fires
        inventory.itemsToRemove[i].count = recepy.source[i].count;
    }
    recepy.targetSlotTexturePosition = SECOND_ITEM_SLOT_POSITION;
    // same thing but for the add
    AddItemToInventoryHandler(recepy.target.slot.item,recepy.target.count,inventory,appState);
}

void ResetCraftingButtonState(AppState& appState)
{
    for (int i = 0; i < GAME_RECEPIES; i++)
    {
        appState.craftingRecepies[i].targetSlotTexturePosition = FIRST_ITEM_SLOT_POSITION;
    }
}

int GetRecepyRequiredItemCount(CraftingRecepy& recepy)
{
    int size = recepy.source.size();
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (recepy.source[i].slot.item == nullptr) continue;
        count++;
    }
    return count;
}