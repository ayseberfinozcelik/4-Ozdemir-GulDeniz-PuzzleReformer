#include "audio.h"

static const char* PickPath(const char* fromRoot, const char* fromBuild) {
    return FileExists(fromRoot) ? fromRoot : fromBuild;
}

void AudioManager::Init() {
    InitAudioDevice();

    const char* bgmPath = PickPath(
        "assets/music/farm.wav",
        "../assets/music/farm.wav"
    );

    if (FileExists(bgmPath)) {
        bgm = LoadMusicStream(bgmPath);
        SetMusicVolume(bgm, 0.35f);   // arkaplan müziği sesi
        PlayMusicStream(bgm);
        bgmLoaded = true;
    }

    const char* winPath = PickPath(
        "assets/sfx/win.wav",
        "../assets/sfx/win.wav"
    );

    if (FileExists(winPath)) {
        winSfx = LoadSound(winPath);
        SetSoundVolume(winSfx, 0.8f);
        winLoaded = true;
    }
}

void AudioManager::Update() {
    if (bgmLoaded) {
        UpdateMusicStream(bgm);
    }
}

void AudioManager::PlayWin() {
    if (winLoaded) {
        PlaySound(winSfx);
    }
}

void AudioManager::Cleanup() {
    if (bgmLoaded) UnloadMusicStream(bgm);
    if (winLoaded) UnloadSound(winSfx);

    CloseAudioDevice();
}