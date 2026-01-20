#include "game.h"
#include "raylib.h"

void Game::Init() {
    grid.Init(6, 6);

    audio.Init();

    float bw = 220;
    float bh = 70;
    m_startBtn = { (GetScreenWidth() - bw) * 0.5f, (GetScreenHeight() * 0.65f), bw, bh };
}

void Game::Update() {

    audio.Update();

    if (m_screen == ScreenState::Intro) 
    {
    Vector2 mp = GetMousePosition();
    m_startHover = CheckCollisionPointRec(mp, m_startBtn);

    if (m_startHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        // Oyun başlamadan önce resetlenmesi gereken şeyler varsa burada yap
        // örn: current level, skor, pozisyonlar, yumurtalar vs.

        m_screen = ScreenState::Playing;
    }
    return; // Intro'dayken oyun update'i çalışmasın
  }
   grid.Update();
    win = grid.IsSolved();

    if (win && !winSoundPlayed) {
    audio.PlayWin();
    winSoundPlayed = true;
    }
    if (m_startHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    m_screen = ScreenState::Playing;
    winSoundPlayed = false;   // <-- reset
    }


}

void Game::Draw() {
        grid.Draw();

    if (m_screen == ScreenState::Intro) {
    ClearBackground(BLACK);

    const char* title = "Rabbit & Eggs";
    int titleSize = 48;
    int tw = MeasureText(title, titleSize);
    DrawText(title, (GetScreenWidth()-tw)/2, (int)(GetScreenHeight()*0.25f), titleSize, RAYWHITE);

    const char* subtitle = "Collect the eggs and bring them to the coop.";
    int subSize = 20;
    int sw = MeasureText(subtitle, subSize);
    DrawText(subtitle, (GetScreenWidth()-sw)/2, (int)(GetScreenHeight()*0.35f), subSize, RAYWHITE);

    // Start butonu (texture yoksa şekille)
    Color btn = m_startHover ? (Color){255,255,255,230} : (Color){255,255,255,200};
    DrawRectangleRounded(m_startBtn, 0.25f, 12, btn);
    DrawRectangleRoundedLines(m_startBtn, 0.25f, 12, (Color){0,0,0,120});

    const char* startTxt = "START";
    int fs = 28;
    int stw = MeasureText(startTxt, fs);
    DrawText(startTxt,
             (int)(m_startBtn.x + (m_startBtn.width - stw)/2),
             (int)(m_startBtn.y + (m_startBtn.height - fs)/2),
             fs,
             (Color){20,20,20,255});

    return; // Intro çizdik, oyun çizimine geçme
}

    if (win) {
        DrawText("YOU WIN!", 360, 640, 28, GREEN);
    }
}

void Game::Cleanup() {
    grid.Cleanup();
    audio.Cleanup();
}