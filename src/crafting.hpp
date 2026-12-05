
#pragma once
#define GAME_RECEPIES 2
#define ARROW_TILE_INDEX 2983



// forward declarations
struct Item;
struct Inventory;
struct InventorySlot;
struct Graphics;
struct AppState;
//

struct CraftingSlot
{
    InventorySlot slot;
    int count;
};

struct CraftingRecepy
{
    CraftingSlot target;
    std::array<CraftingSlot,2> source;
    SDL_Texture* targetSlotTexture = nullptr; // Currently unchanged from the base inventory slot but kept in case it wants to be changed :)
    int targetSlotTexturePosition = 1; // Currently the button can be either position 1 for unselected or 2 for selected -- they follow the defined values in inventory.hpp
};

struct Vector2;

void InitCraftingRecepies(AppState& appState);
void RenderCraftingMenu(AppState& appState);
void CraftingHandler(AppState& appState,SDL_Event& event);
void HandleCraftingCost(Inventory& inventory, CraftingRecepy& recepy, SDL_Renderer& renderer,AppState& appState);
void ResetCraftingButtonState(AppState& appState);
void DrawSourceSlots(AppState& appState,CraftingRecepy& recepy, Vector2& initPosition, SDL_FRect& src, int x, int y);
void DrawTargetSlot(AppState& appState, CraftingRecepy& recepy, Vector2& initPosition, SDL_FRect& src, int x, int y);
int GetRecepyRequiredItemCount(CraftingRecepy& recepy);
void DrawArrow(AppState& appState, int x, int y, Vector2& initialPosition);