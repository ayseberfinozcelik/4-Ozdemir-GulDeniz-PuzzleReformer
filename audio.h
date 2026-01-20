#pragma once
#include "raylib.h"

class AudioManager {
public:
    void Init();
    void Update();
    void Cleanup();

    void PlayWin();

private:
    Music bgm{};
    Sound winSfx{};

    bool bgmLoaded = false;
    bool winLoaded = false;
};