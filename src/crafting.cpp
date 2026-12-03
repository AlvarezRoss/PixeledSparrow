#include "helper.hpp"
#include "items.hpp"
#include "inventory.hpp"
#include "crafting.hpp"


void InitCraftingRecepies(AppState& appState)
{
    appState.craftingRecepies[0].target.item = &appState.gameItems[ITEM_FENCE];
    appState.craftingRecepies[0].source.item = &appState.gameItems[ITEM_WOOD];
    appState.craftingRecepies[0].sourceCount = 2;
    appState.craftingRecepies[0].targetCount = 1;
    appState.craftingRecepies[0].targetSlotTexture = appState.graphics->inventorySlot;
    appState.craftingRecepies[0].targetSlotTexturePosition = FIRST_ITEM_SLOT_POSITION;
    UpdateItemSlotText(*appState.renderer,*appState.graphics->textFont,
                appState.craftingRecepies[0].source,*appState.craftingRecepies[0].source.item,appState.craftingRecepies[0].sourceCount);


}

void RenderCraftingMenu(AppState& appState)
{
    const float separation = 50.0f;
    for (int i = 0; i < GAME_RECEPIES; i++)
    {
        Vector2 initPosition = GetItemWindowPosition(appState);
        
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
        RenderMenuSlot(appState,appState.craftingRecepies[i].source,i,i,initPosition,src,*appState.graphics->inventorySlot);
        RenderInventoryItems(appState,appState.craftingRecepies[i].source.dest,
            appState.craftingRecepies[i].source.item,appState.craftingRecepies[i].source);
        RenderItemCount(appState.craftingRecepies[i].source,appState.craftingRecepies[i].sourceCount,*appState.renderer,appState.craftingRecepies[i].source.dest);

        RenderMenuSlot(appState,appState.craftingRecepies[i].target,i+1,i,initPosition,src,*appState.craftingRecepies[i].targetSlotTexture);
        RenderInventoryItems(appState,appState.craftingRecepies[i].target.dest,
            appState.craftingRecepies[i].target.item,appState.craftingRecepies[i].target);
    }
}

void CraftingHandler(AppState& appState, SDL_Event& event)
{
    SDL_GetMouseState(&appState.cursor.position.x,&appState.cursor.position.y);
    const SDL_FPoint mousePoint = {appState.cursor.position.x, appState.cursor.position.y};
    if (appState.mouseButton != SDL_BUTTON_LMASK) return;

    for (int i = 0; i < GAME_RECEPIES; i++)
    {
        if (SDL_PointInRectFloat(&mousePoint,&appState.craftingRecepies[i].target.dest))
        {
            HandleCraftingCost(appState.inventory,appState.craftingRecepies[i],*appState.renderer, appState);
            break;
        }
    }
}

void HandleCraftingCost(Inventory& inventory, CraftingRecepy& recepy, SDL_Renderer& renderer,AppState& appState)
{
    Item* item = CheckEnoughItems(inventory,*recepy.source.item,recepy.sourceCount);
    if (item == nullptr) return;
    inventory.itemToRemove = item; // Sets the item pointer so that it gets removed when the event SDL handler fires
    inventory.countToRemove = recepy.sourceCount;
    recepy.targetSlotTexturePosition = SECOND_ITEM_SLOT_POSITION;
    // same thing but for the add
    AddItemToInventoryHandler(recepy.target.item,recepy.targetCount,inventory,appState);
}

void ResetCraftingButtonState(AppState& appState)
{
    for (int i = 0; i < GAME_RECEPIES; i++)
    {
        appState.craftingRecepies[i].targetSlotTexturePosition = FIRST_ITEM_SLOT_POSITION;
    }
}