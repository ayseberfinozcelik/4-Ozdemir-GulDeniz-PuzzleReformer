#pragma once
#include "raylib.h"

struct Assets {
    Texture2D bg{};
    Texture2D board{};
    Texture2D tileSlot{};
    Texture2D hoverGlow{};

    Texture2D straight{};
    Texture2D elbow{};
    Texture2D tee{};
    Texture2D cross{};
    Texture2D source{};
    Texture2D sink{};

    Texture2D water;
    Texture2D egg;
    Texture2D chickenHouse;
    Texture2D furniture;  
    
    void Load();
    void Unload();
};
