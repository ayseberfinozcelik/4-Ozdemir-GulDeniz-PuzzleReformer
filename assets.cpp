#include "assets.h"
#include "raylib.h"

// helper: project root'ta mı, build içinden mi çalışıyoruz?
static const char* PickPath(const char* fromRoot, const char* fromBuild) {
    return FileExists(fromRoot) ? fromRoot : fromBuild;
}

void Assets::Load() {
    Image img;

    // ======================
    // BACKGROUND
    // ======================
    const char* bgPath = PickPath(
        "assets/textures/background.png",
        "../assets/textures/background.png"
    );

    img = LoadImage(bgPath);
    bg = LoadTextureFromImage(img);
    UnloadImage(img);

    TraceLog(LOG_INFO, "BG LOADED id=%d w=%d h=%d (%s)",
             (int)bg.id, bg.width, bg.height, bgPath);

    // ======================
    // UI: WATER
    // ======================
    const char* waterPath = PickPath(
        "assets/textures/ui/water.png",
        "../assets/textures/ui/water.png"
    );
    img = LoadImage(waterPath);
    water = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(water, TEXTURE_FILTER_POINT);

    TraceLog(LOG_INFO, "WATER LOADED id=%d w=%d h=%d (%s)",
             (int)water.id, water.width, water.height, waterPath);

    // ======================
    // UI: EGG
    // ======================
    const char* eggPath = PickPath(
        "assets/textures/ui/egg.png",
        "../assets/textures/ui/egg.png"
    );
    img = LoadImage(eggPath);
    egg = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(egg, TEXTURE_FILTER_POINT);

    TraceLog(LOG_INFO, "EGG LOADED id=%d w=%d h=%d (%s)",
             (int)egg.id, egg.width, egg.height, eggPath);

    // ======================
    // UI: CHICKEN HOUSE
    // ======================
    const char* housePath = PickPath(
        "assets/textures/ui/chicken_house.png",
        "../assets/textures/ui/chicken_house.png"
    );
    img = LoadImage(housePath);
    chickenHouse = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(chickenHouse, TEXTURE_FILTER_POINT);

    TraceLog(LOG_INFO, "HOUSE LOADED id=%d w=%d h=%d (%s)",
             (int)chickenHouse.id, chickenHouse.width, chickenHouse.height, housePath);

    // ======================
    // WORLD: BASIC FURNITURE (sprite sheet)
    // ======================
    const char* furnPath = PickPath(
        "assets/textures/world/Basic Furniture.png",
        "../assets/textures/world/Basic Furniture.png"
    );
    img = LoadImage(furnPath);
    furniture = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(furniture, TEXTURE_FILTER_POINT);

    TraceLog(LOG_INFO, "FURNITURE LOADED id=%d w=%d h=%d (%s)",
             (int)furniture.id, furniture.width, furniture.height, furnPath);
}

void Assets::Unload() {
    if (furniture.id)    UnloadTexture(furniture);
    if (chickenHouse.id) UnloadTexture(chickenHouse);
    if (egg.id)          UnloadTexture(egg);
    if (water.id)        UnloadTexture(water);
    if (bg.id)           UnloadTexture(bg);
}