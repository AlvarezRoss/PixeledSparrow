
#pragma once
#define GAME_RECEPIES 1





// forward declarations
struct Item;
struct Inventory;
struct InventorySlot;
struct Graphics;
struct AppState;
//


struct CraftingRecepy
{
    InventorySlot target;
    InventorySlot source;
    int sourceCount;
    int targetCount;
    SDL_Texture* targetSlotTexture = nullptr; // Currently unchanged from the base inventory slot but kept in case it wants to be changed :)
    int targetSlotTexturePosition = 1; // Currently the button can be either position 1 for unselected or 2 for selected -- they follow the defined values in inventory.hpp
};

void InitCraftingRecepies(AppState& appState);
void RenderCraftingMenu(AppState& appState);
void CraftingHandler(AppState& appState,SDL_Event& event);
void HandleCraftingCost(Inventory& inventory, CraftingRecepy& recepy, SDL_Renderer& renderer,AppState& appState);
void ResetCraftingButtonState(AppState& appState);
