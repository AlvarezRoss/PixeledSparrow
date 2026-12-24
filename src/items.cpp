#include "helper.hpp"
#include "items.hpp"
#include "map.hpp"


void InitItem(AppState& appState, std::string& itemXML)
{
    if (appState.currentItemIndex >= GAME_ITEMS) return;
    size_t closing = 0;
    size_t open = 0;
    int dataPoints = 3; // Number of data items in the XML we need to parse
    for (int i = 0; i < dataPoints; i++)
    {
        closing = itemXML.find(">",closing);
        closing++;
        open = itemXML.find("<",closing);
        
        std::string value = itemXML.substr(closing,open-closing);
        
        switch (i)
        {
        case 0:
            appState.gameItems[appState.currentItemIndex].name = static_cast<ITEM>(std::atoi(value.c_str()));
            break;
        case 1:
            appState.gameItems[appState.currentItemIndex].itemType = static_cast<ITEM_TYPE>(std::atoi(value.c_str()));
            break;
        case 2:
            appState.gameItems[appState.currentItemIndex].tileSetId = std::atoi(value.c_str());
            break;
        default:
            break;
        }

        closing = itemXML.find(">",open);
        closing++;
    }
    

    appState.gameItems[appState.currentItemIndex].texture = appState.graphics->mapTexture;
    appState.currentItemIndex++;
}
// To be called from app init function
void InitGameItems(AppState& appState)
{
    std::string xmlPath = "assets/items.xml"; 

    std::ifstream fileStream(xmlPath);
    if (!fileStream.is_open()) return;

    std::stringstream buffer;
    buffer << fileStream.rdbuf();

    std::string xmlItems = buffer.str();
    ItemInitHandler(xmlItems,appState);
}

void ItemInitHandler(std::string xmlItems,AppState& appState)
{
    size_t startPosition = 0;
    for (int i = 0; i < GAME_ITEMS; i++)
    {
        size_t itemBeginPos = xmlItems.find("<item",startPosition);
        size_t closing = xmlItems.find(">",itemBeginPos);
        startPosition = closing + 1;
        size_t itemEnd = xmlItems.find("</item>",startPosition);
        //--itemEnd;

        std::string itemString = xmlItems.substr(startPosition,itemEnd-startPosition);
        InitItem(appState,itemString);
    }
}
// This function is used to set the data from the game items array to an item that will be added to the player's invetory
void SetItemData(Item& item, ITEM itemName, AppState& appState)
{
    item.texture = appState.graphics->mapTexture;
    item.name = itemName;
    for (int i = 0; i < appState.currentItemIndex; ++i)
    {
        if (appState.gameItems[i].name == itemName)
        {
            item.tileSetId = appState.gameItems[i].tileSetId;
            item.itemType = appState.gameItems[i].itemType;
        }
    }
}

void RenderItemCount(InventorySlot& slot, int count, SDL_Renderer& renderer, SDL_FRect dest)
{
    if (count == 0) return;
    if (slot.textSurface == nullptr || slot.textTexture == nullptr) return;
    SDL_FRect textRect = {
        dest.x + slot.textSurface->w / 2.0f,
        dest.y + slot.textSurface->h / 2.0f,
        (float)slot.textSurface->w,
        (float)slot.textSurface->h
    };

    if (!SDL_RenderTexture(&renderer,slot.textTexture,nullptr,&textRect))
    {
        SDL_Log("Could not render item text: %s",SDL_GetError());
        return;
    }
}

void UpdateItemSlotText(SDL_Renderer& renderer, TTF_Font& font, InventorySlot& slot, Item& item, int count)
{
    int x = 0;
    if (count == 0) x = item.count;
    else x = count;

    slot.text = "x"+ std::to_string(x);
    if (slot.textSurface != nullptr)
    {
        SDL_DestroySurface(slot.textSurface);
    } 
    slot.textSurface = TTF_RenderText_Blended(&font,slot.text.c_str(),slot.text.length(),SDL_Color{0,0,0,255});
    if (slot.textTexture != nullptr)
    {
        SDL_DestroyTexture(slot.textTexture);
    } 
    slot.textTexture = SDL_CreateTextureFromSurface(&renderer,slot.textSurface);
}

Item* GetItemByName(ITEM name, AppState& appState)
{
    for (int i = 0 ; i < appState.inventory.currentSlot; i++)
    {
        if (appState.inventory.items[i].name == name) return &appState.inventory.items[i];
    }
    return nullptr;
}