#include "assets.h"
#include "raylib.h"

void Assets::Load() {
    Image img;

    if (FileExists("assets/textures/background.png")) {
        img = LoadImage("assets/textures/background.png");
    } else {
        img = LoadImage("../assets/textures/background.png");
    }

    bg = LoadTextureFromImage(img);
    UnloadImage(img);

    TraceLog(LOG_INFO, "BG LOADED FIXED id=%d w=%d h=%d",
             (int)bg.id, bg.width, bg.height);
}

void Assets::Unload() {
    if (bg.id) UnloadTexture(bg);
}