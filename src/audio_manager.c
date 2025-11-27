#include "audio_manager.h"

void UpdateBackgroundMusic(Assets *assets, GameSettings *settings, GameScreen currentScreen, bool audioAvailable) {
    if (!audioAvailable || !assets->musicLoaded || !settings->musicEnabled) {
        return;
    }

    // On HOME and SHOP: play lobby.mp3
    if (currentScreen == SCREEN_HOME || currentScreen == SCREEN_SHOP)
    {
        if (!IsMusicStreamPlaying(assets->lobbyMusic))
        {
            StopMusicStream(assets->songMusic);
            PlayMusicStream(assets->lobbyMusic);
            settings->musicFadeTimer = 0.0f;
        }
        UpdateMusicStream(assets->lobbyMusic);
        
        // Progressive fade in over 9 seconds
        if (settings->musicFadeTimer < 9.0f)
        {
            settings->musicFadeTimer += GetFrameTime();
            float fadeVolume = (settings->musicFadeTimer / 9.0f) * settings->musicVolume;
            SetMusicVolume(assets->lobbyMusic, fadeVolume);
        }
        else
        {
            SetMusicVolume(assets->lobbyMusic, settings->musicVolume);
        }
    }
    // On INTRO: stop all music
    else if (currentScreen == SCREEN_INTRO)
    {
        StopMusicStream(assets->lobbyMusic);
        StopMusicStream(assets->songMusic);
    }
    // On GAME, LOADING, VICTORY, GAMEOVER: play song.mp3
    else if (currentScreen == SCREEN_GAME || currentScreen == SCREEN_LOADING || 
             currentScreen == SCREEN_VICTORY || currentScreen == SCREEN_GAMEOVER)
    {
        if (!IsMusicStreamPlaying(assets->songMusic))
        {
            StopMusicStream(assets->lobbyMusic);
            PlayMusicStream(assets->songMusic);
            settings->musicFadeTimer = 0.0f;
        }
        UpdateMusicStream(assets->songMusic);
        
        // Progressive fade in over 10 seconds
        if (settings->musicFadeTimer < 10.0f)
        {
            settings->musicFadeTimer += GetFrameTime();
            float fadeVolume = (settings->musicFadeTimer / 10.0f) * settings->musicVolume;
            SetMusicVolume(assets->songMusic, fadeVolume);
        }
        else
        {
            SetMusicVolume(assets->songMusic, settings->musicVolume);
        }
    }
    // Fallback for other screens
    else
    {
        if (IsMusicStreamPlaying(assets->lobbyMusic))
        {
            UpdateMusicStream(assets->lobbyMusic);
            if (settings->musicFadeTimer >= 9.0f)
                SetMusicVolume(assets->lobbyMusic, settings->musicVolume);
        }
        if (IsMusicStreamPlaying(assets->songMusic))
        {
            UpdateMusicStream(assets->songMusic);
            if (settings->musicFadeTimer >= 10.0f)
                SetMusicVolume(assets->songMusic, settings->musicVolume);
        }
    }
}
