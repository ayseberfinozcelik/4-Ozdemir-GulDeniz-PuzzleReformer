#pragma once
#include "raylib.h"
#include "grid.h"
#include "audio.h"

enum class ScreenState {
    Intro,
    Playing
};

class Game {
public:
    void Init();
    void Update();
    void Draw();
    void Cleanup();

private:
    // -------- INTRO SCREEN --------
    ScreenState m_screen = ScreenState::Intro;
    Rectangle m_startBtn{};
    bool m_startHover = false;

    Texture2D introBackground{};
    bool introBgLoaded = false;

    int screenW = 900;
    int screenH = 700;

    // -------- GAME --------
    Grid grid;
    bool win = false;

    AudioManager audio;
    bool winSoundPlayed = false;

};