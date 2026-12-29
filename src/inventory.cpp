
#include "map.hpp"
#include "helper.hpp"
#include "inventory.hpp"

void InitInventory(AppState& appState, Graphics& graphics)
{
    appState.inventory.itemSelectionTexture = graphics.itemSelector;
    appState.inventory.inventoryTexture = graphics.inventoryUi;
    appState.inventory.itemSlotTexture = graphics.inventorySlot;
    appState.inventory.textFont = graphics.textFont;
}

void RenderItemSelector(AppState& appState)
{
    const float yDistanceFromPlayer = 1.25;

    float uiLayerWidth = appState.graphics->itemSelector->w;
    float uiLayerHeight = appState.graphics->itemSelector->h;
    SDL_FRect src = {0,0,uiLayerWidth,uiLayerHeight};

    appState.uiX = appState.camera.Position.x + appState.camera.width/4.0f;
    appState.uiY = appState.camera.Position.y + appState.camera.height / yDistanceFromPlayer;
    float drawX;
    float drawY;
    WorldToScreen(appState.camera,appState.uiX,appState.uiY,drawX,drawY);

    SDL_FRect dest = {drawX,drawY,uiLayerWidth,uiLayerHeight};

    if (!SDL_RenderTexture(appState.renderer,appState.graphics->itemSelector,&src,&dest))
    {
        SDL_Log("Cannot render UI Layer: %s",SDL_GetError());
    }
    return;
}

void RenderItemSlots(AppState& appState, Inventory& inventory)
{
    int slotCount = std::size(inventory.itemSelectorSlots);
    for (int count = 0; count < slotCount; count++)
    {
        SDL_FRect src = {ITEM_SLOT_X,ITEM_SLOT_Y,ITEM_SLOT_WIDTH,ITEM_SLOT_HEIGHT};
        if (inventory.selectedItemIndex == count)
        {
            src.x = ITEM_SLOT_X + ITEM_SLOT_WIDTH*SECOND_ITEM_SLOT_POSITION + SELECTED_BUTTON_OFFSET;
        }

        inventory.itemSelectorSlots[count].worldX = appState.uiX + INVENTORY_OFFSET + ITEM_SLOT_WIDTH * count;
        inventory.itemSelectorSlots[count].worldY = appState.uiY + INVENTORY_TOP_TO_BUTTONS;
        WorldToScreen(appState.camera,
                        inventory.itemSelectorSlots[count].worldX,
                        inventory.itemSelectorSlots[count].worldY,
                        inventory.itemSelectorSlots[count].drawX,
                        inventory.itemSelectorSlots[count].drawY);
        inventory.itemSelectorSlots[count].dest = {inventory.itemSelectorSlots[count].drawX,inventory.itemSelectorSlots[count].drawY,
                                                    ITEM_SLOT_WIDTH,ITEM_SLOT_HEIGHT};

        if(!SDL_RenderTexture(appState.renderer,inventory.itemSlotTexture,&src,&inventory.itemSelectorSlots[count].dest))
        {
            SDL_Log("Cannot render Item Selection Slots number %d : %s",count,SDL_GetError());
        }
        if (inventory.itemSelectorSlots[count].item == nullptr) continue;
        RenderInventoryItems(appState,inventory.itemSelectorSlots[count].dest,inventory.itemSelectorSlots[count].item, inventory.itemSelectorSlots[count]);
    }
    return;
}


void RenderInventoryWindow(AppState& appState, Inventory& inventory)
{
    SDL_FRect src = {ITEM_SLOT_X,ITEM_SLOT_Y,ITEM_SLOT_WIDTH,ITEM_SLOT_HEIGHT};
    int slotCounter = 0;
    Vector2 initPosition = GetItemWindowPosition(appState);
    if (initPosition.x < 0) return;
    for (int y = 0; y < INVENTORY_ROWS; y++)
    {
        for (int x = 0; x < INVENTORY_COLUMNS; x++)
        {
            if (slotCounter > 25) return;
            RenderMenuSlot(appState,inventory.inventorySlots[slotCounter],x,y,initPosition,src,*appState.graphics->inventorySlot);
            if (inventory.inventorySlots[slotCounter].item != nullptr)
                RenderInventoryItems(appState,inventory.inventorySlots[slotCounter].dest,inventory.inventorySlots[slotCounter].item,inventory.inventorySlots[slotCounter]);
            ++slotCounter;
        }
    }
}

void ProcessInventory(AppState& appState, Inventory& inventory, SDL_Event& event)
{
    if (event.key.repeat) return;
    if (appState.mouseButton != SDL_BUTTON_LMASK) return;

    const int inventorySize = inventory.inventorySlots.size();
    const SDL_FPoint mousePoint = {appState.cursor.position.x,appState.cursor.position.y}; 
    for (int i = 0; i < inventorySize ; i++)
    {
        if (SDL_PointInRectFloat(&mousePoint,&inventory.inventorySlots[i].dest))
        {
            HandleInventorySelection(inventory,inventory.inventorySlots[i],*appState.renderer);
        }
    }

    const int itemSelectorSize = inventory.itemSelectorSlots.size();
    for (int i = 0; i < itemSelectorSize; i++)
    {
        if (SDL_PointInRectFloat(&mousePoint,&inventory.itemSelectorSlots[i].dest))
        {
            HandleInventorySelection(inventory,inventory.itemSelectorSlots[i],*appState.renderer);
        }
    }
}

void HandleInventorySelection(Inventory& inventory, InventorySlot& slot, SDL_Renderer& renderer)
{
    if (inventory.selectedItem == nullptr && slot.item == nullptr) return;
    if (inventory.selectedItem == nullptr)
    {
        inventory.selectedItem = slot.item;
        inventory.srcSlot = &slot;
        return;
    }
    if (slot.item != nullptr) return;
    inventory.srcSlot->item = nullptr;
    slot.item = inventory.selectedItem;
    inventory.selectedItem = nullptr;
    UpdateItemSlotText(renderer,*inventory.textFont,slot,*slot.item,0);
}
void RenderInventoryItems(AppState& appState, SDL_FRect& drawRectangle, Item* item, InventorySlot& itemSlot)
{
    if(item == nullptr) return;
    float tileX = item->tileSetId % appState.map->numberOfColumns;
    float tileY = item->tileSetId / appState.map->numberOfColumns;
    SDL_FRect src = {tileX * TILE_SIZE,tileY* TILE_SIZE,TILE_SIZE,TILE_SIZE};
    
    if (!SDL_RenderTexture(appState.renderer,item->texture,&src,&drawRectangle))
    {
        SDL_Log("Could not render item texture: %s \n",SDL_GetError());
    }
    
    if (item->count > 1) RenderItemCount(itemSlot,item->count,*appState.renderer,drawRectangle);
  
    return;
}

void UpdateItemSelector(Inventory& inventory)
{
    const bool* keys = SDL_GetKeyboardState(nullptr);
    if (!keys) return;

    if (keys[SDL_SCANCODE_1]) inventory.selectedItemIndex = 0;
    else if (keys[SDL_SCANCODE_2]) inventory.selectedItemIndex = 1;
    else if (keys[SDL_SCANCODE_3]) inventory.selectedItemIndex = 2;
    else if (keys[SDL_SCANCODE_4]) inventory.selectedItemIndex = 3;
    else if (keys[SDL_SCANCODE_5]) inventory.selectedItemIndex = 4;
    else if (keys[SDL_SCANCODE_6]) inventory.selectedItemIndex = 5;
    else if (keys[SDL_SCANCODE_7]) inventory.selectedItemIndex = 6;

    // This can set the itemInUse as a nullptr. Ensure to check if not nullptr before doing anything with it
    inventory.itemInUse = inventory.itemSelectorSlots[inventory.selectedItemIndex].item; 
    
}

void AddInitialItems(AppState& appState)
{
    
    for (int i = 0; i < GAME_ITEMS ; i++)
    {
        int count = 1;
        if (appState.gameItems[i].itemType == ITEM_TYPE::SEED || appState.gameItems[i].itemType == ITEM_TYPE::STRUCTURE) count = 30;
        AddItemToInventoryHandler(&appState.gameItems[i],count,appState.inventory,appState);
    }
}
void AddItemToInventoryHandler(Item *item, int count, Inventory& inventory,AppState& appState)
{
    if (item == nullptr) return;
    InventorySlot* slot = GetInventorySlot(inventory,item);
    if (slot == nullptr)
    {
        AddNewItemToInventory(item,inventory,*appState.renderer,count,*appState.graphics->textFont);
        return;
    }
    AddExistingItemToInventory(*slot->item,inventory,*appState.renderer,*slot,count,*appState.graphics->textFont);
    return;
}

void AddNewItemToInventory(Item *item, Inventory& inventory, SDL_Renderer& renderer, int count, TTF_Font& font)
{
    if (item == nullptr) return;
    inventory.items[inventory.currentSlot] = *item;
    inventory.items[inventory.currentSlot].count = count;
    InventorySlot* freeSlot = GetFreeInventorySlot(inventory);
    if (freeSlot == nullptr) return;
    freeSlot->item = &inventory.items[inventory.currentSlot];
    UpdateItemSlotText(renderer,font,*freeSlot,*item,count);
    inventory.currentSlot++;
}

void AddExistingItemToInventory(Item& item, Inventory& inventory, SDL_Renderer& renderer, InventorySlot& slot, int count, TTF_Font& font)
{
    item.count += count;
    UpdateItemSlotText(renderer,font,slot,item,0);
    
}
void SetInventoryItemsNone(Inventory& inventory)
{
    int size = inventory.items.size();
    for (int i = 0; i < size; i++)
    {
        inventory.items[i].name = ITEM_NONE;
    }
}

// Function return the item slot ptr to enable updating its text surface and texture
InventorySlot* GetInventorySlot(Inventory& inventory, Item* item)
{
    if (item == nullptr) return nullptr;
    int inventorySlotCount = inventory.inventorySlots.size();
    int itemSelectorCount = inventory.itemSelectorSlots.size();
    for (int i = 0 ; i < inventorySlotCount; i++)
    {
        if (inventory.inventorySlots[i].item == nullptr) continue;
        if (inventory.inventorySlots[i].item->name == item->name) return &inventory.inventorySlots[i]; 
    }
    for (int i = 0 ; i < itemSelectorCount ; i++)
    {
        if (inventory.itemSelectorSlots[i].item == nullptr) continue;
        if (inventory.itemSelectorSlots[i].item->name == item->name) return &inventory.itemSelectorSlots[i];
    }
    return nullptr;
}
void RemoveItemsFromInventoryHandler(Inventory& inventory, SDL_Renderer& renderer)
{
    for (int i = 0; inventory.itemsToRemove[i].item != nullptr; i++)
    {
        RemoveItemFromInventory(inventory.itemsToRemove[i].item,inventory.itemsToRemove[i].count,inventory,renderer);
        inventory.itemsToRemove[i].item = nullptr;
        inventory.itemsToRemove[i].count = 0;
    }
}
void RemoveItemFromInventory(Item* item, int quantity, Inventory& inventory, SDL_Renderer& renderer)
{
    InventorySlot* slot = GetInventorySlot(inventory,item); // function alreadty checks for nullptr
    if (slot == nullptr) return;

    slot->item->count -= quantity;
    if (slot->item->count < 1)
    {
        slot->item = nullptr;
        return;
    }
    
    UpdateItemSlotText(renderer,*inventory.textFont,*slot,*slot->item,0);
}
// This function returs a item ptr to the crafting system so that it can set it be deleted on the event handler SDL callback
Item* CheckEnoughItems(Inventory& inventory, Item& item, int count)
{
    InventorySlot* slot = GetInventorySlot(inventory,&item);
    if (slot == nullptr) return nullptr;
    if (slot->item == nullptr) return nullptr;
    if (slot->item->count < count) return nullptr;

    return slot->item;
}

InventorySlot* GetFreeInventorySlot(Inventory& inventory)
{
    int inventorySize = inventory.inventorySlots.size();

    for (int i = 0; i < inventorySize; i++)
    {
        if (inventory.inventorySlots[i].item == nullptr) return &inventory.inventorySlots[i];
    }

    inventorySize = inventory.itemSelectorSlots.size();

    for (int i = 0 ; i < inventorySize; i++)
    {
        if(inventory.itemSelectorSlots[i].item == nullptr) return &inventory.itemSelectorSlots[i];
    }
    
    return nullptr;
}

ItemToRemove* GetItemToRemoveSlot(Inventory& inventory)
{
    int size = inventory.itemsToRemove.size();

    for (int i = 0; i < size; i++)
    {
        if (inventory.itemsToRemove[i].item != nullptr) continue;
        return &inventory.itemsToRemove[i];
    }

    return nullptr;
}