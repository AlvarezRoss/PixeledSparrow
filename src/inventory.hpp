#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "items.hpp"

#define ITEM_SLOT_X 2
#define ITEM_SLOT_Y 93
#define ITEM_SLOT_WIDTH 44
#define ITEM_SLOT_HEIGHT 52
#define SECOND_ITEM_SLOT_POSITION 2
#define FIRST_ITEM_SLOT_POSITION 1
#define INVENTORY_TOP_TO_BUTTONS 30
#define INVENTORY_OFFSET 20
#define INVENTORY_X 137
#define INVENTORY_Y 12
#define INVENTORY_WIDTH 110
#define INVENTORY_COLUMNS 5
#define INVENTORY_ROWS 5
#define INVENTORY_SCREEN_OFFSET 300
#define SELECTED_BUTTON_OFFSET 7



enum ItemSlotState
{
    ITEM_SLOT_SELECTED,
    ITEM_SLOT_UNSELECTED,
    ITEM_SLOT_EMPTY
};

enum InventoryState
{
    INVENTORY_CLOSED,
    INVENTORY_OPENED,
    INVENTORY_CRAFT_MENU
};

struct InventorySlot
{
    Item *item = nullptr;
    SDL_Surface* textSurface = nullptr;
    SDL_Texture* textTexture = nullptr;
    std::string text;
    float worldX;
    float worldY;
    float drawX;
    float drawY;
    float indexX;
    float indexY;
    SDL_FRect dest;
};

struct ItemToRemove
{
    Item* item;
    int count;
};

struct Inventory
{
    std::array<InventorySlot,25> inventorySlots = {};
    std::array<InventorySlot,7> itemSelectorSlots = {};
    std::array<Item,20> items = {};
    SDL_Texture *inventoryTexture = nullptr;
    SDL_Texture *itemSelectionTexture = nullptr;
    SDL_Texture * itemSlotTexture = nullptr;
    TTF_Font* textFont = nullptr;
    bool open = false;
    int selectedItemIndex = 0; // Used in the selector bar
    Item *selectedItem = nullptr;
    Item *itemInUse = nullptr;
    InventorySlot *srcSlot = nullptr;
    InventorySlot *destSlot = nullptr;
    int currentSlot = 0;
    std::array<ItemToRemove,5> itemsToRemove = {}; // This pointer is necessary to keep track of the item that needs to be deleted as it will be handled in the app event function to prevent multiple deletes as it only runs once per event
    Item *itemToAdd = nullptr;
    int countToAdd = 0;
};

// Forward declaration

struct Entity;
struct Graphics;
struct AppState;

void InitInventory(AppState& appState, Graphics& graphics);
void RenderItemSelector(AppState& appState);
void RenderItemSlots(AppState& appState, Inventory& inventory);
void RenderInventoryWindow(AppState& appState, Inventory& inventory);
void ProcessInventory(AppState& appState, Inventory& inventory, SDL_Event& event);
void HandleInventorySelection(Inventory& inventory, InventorySlot& slot, SDL_Renderer& renderer);
void RemoveItemsFromInventoryHandler(Inventory& inventory, SDL_Renderer& renderer);
void RenderInventoryItems(AppState& appState, SDL_FRect& drawRectangle, Item* item, InventorySlot& itemSlot);
void UpdateItemSelector(Inventory& inventory);
void AddItemToInventoryHandler(Item *item, int count, Inventory& inventory, AppState& appState);
void AddNewItemToInventory(Item *item, Inventory& inventory, SDL_Renderer& renderer, int count, TTF_Font& font);
void AddExistingItemToInventory(Item& item, Inventory& inventory, SDL_Renderer& renderer, InventorySlot& slot, int count, TTF_Font& font);
void RemoveItemFromInventory(Item *item, int quantity, Inventory& inventory, SDL_Renderer& renderer);
void AddInitialItems(AppState& appState);
void SetInventoryItemsNone(Inventory& inventory);
InventorySlot* GetInventorySlot(Inventory& inventory, Item* item);
Item* CheckEnoughItems(Inventory& inventory, Item& item, int count);
InventorySlot* GetFreeInventorySlot(Inventory& inventory);
ItemToRemove* GetItemToRemoveSlot(Inventory& inventory);