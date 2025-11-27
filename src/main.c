/**
 * @brief Entry point for the NoomEternal client.
 *
 * Initializes the window, audio, configuration, assets, and game state.
 * Handles the main loop, including screen transitions, audio playback,
 * UI rendering, settings updates, and game logic updates, while respecting
 * the user's configuration preferences. On exit, saves configuration,
 * unloads assets, shuts down audio (if available), and closes the window.
 *
 * @return Exit status code (0 if successful).
 */
#include "raylib.h"
#include "types.h"
#include "ui.h"
#include "game_logic.h"
#include "config.h"
#include "network_client.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h> // For getpid()

#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 800
#define CONFIG_FILE "config/client.ini"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "NoomEternal");
    SetTargetFPS(60);
    
    // Try to initialize audio
    InitAudioDevice();
    bool audioAvailable = IsAudioDeviceReady();
    
    if (!audioAvailable)
    {
        printf("WARNING: Audio device not available. Music will be disabled.\n");
    }

    // Charger la configuration
    ClientConfig config;
    LoadConfig(&config, CONFIG_FILE);

    GameScreen currentScreen = SCREEN_INTRO;
    float transitionAlpha = 0.0f;
    
    // Initialiser le player depuis la config
    PlayerData player = {
        .level = config.playerLevel,
        .xp = config.playerXP,
        .maxXP = config.playerMaxXP,
        .souls = config.playerSouls,
        .selectedCoin = config.selectedCoin
    };
    strncpy(player.name, config.playerName, sizeof(player.name) - 1);
    strncpy(player.serverIP, config.serverIP, sizeof(player.serverIP) - 1);
    strncpy(player.username, config.username, sizeof(player.username) - 1);
    player.serverPort = config.serverPort;

    // Force a unique username based on PID, ignoring config to prevent issues
    srand(time(NULL) + getpid());
    snprintf(player.username, sizeof(player.username), "Player_%d", getpid());
    // Ensure null termination and no overflow
    player.username[sizeof(player.username) - 1] = '\0';
    
    // Initialiser les settings depuis la config
    GameSettings settings = {
        .musicVolume = config.musicVolume,
        .sfxVolume = config.sfxVolume,
        .showFPS = config.showFPS,
        .musicEnabled = config.musicEnabled,
        .pageTransitionAlpha = 0.0f,
        .isTransitioning = false,
        .targetScreen = SCREEN_INTRO,
        .musicFadeTimer = 0.0f,
        .netClient = NULL,
        .onlineState = ONLINE_STATE_IDLE,
        .onlineMatchRequested = false,
        .onlineMatchActive = false,
        .onlineMatchReady = false,
        .onlineMatchCancelRequested = false,
        .onlineStatus = {0},
        .onlineError = {0},
        .onlineLastMatch = false
    };
    
    Assets assets = {0};
    LoadAssets(&assets);

    NetworkClient netClient;
    NetworkClient_Init(&netClient);
    settings.netClient = &netClient;
    
    bool showSettings = false;
    
    float loadingProgress = 0.0f;
    bool coinOwned[6];
    for (int i = 0; i < 6; i++)
        coinOwned[i] = config.coinOwned[i];
    int coinPrices[6] = {0, 100, 150, 200, 250, 300};
    int currentShopCoin = 0;
    
    GameState game;
    InitGameBoard(&game);
    
    while (!WindowShouldClose())
    {
        NetworkClient *activeClient = settings.netClient;

        if (settings.onlineMatchCancelRequested)
        {
            settings.onlineMatchCancelRequested = false;
            settings.onlineMatchRequested = false;
            settings.onlineMatchActive = false;
            settings.onlineMatchReady = false;
            settings.onlineState = ONLINE_STATE_IDLE;
            settings.onlineStatus[0] = '\0';
            settings.onlineLastMatch = false;
            if (activeClient)
            {
                NetworkClient_Disconnect(activeClient);
                NetworkClient_Init(activeClient);
            }
        }

        if (settings.onlineMatchRequested)
        {
            settings.onlineMatchRequested = false;
            settings.onlineError[0] = '\0';

            if (activeClient)
            {
                NetworkClient_Disconnect(activeClient);
                NetworkClient_Init(activeClient);
            }

            memset(game.board, 0, sizeof(game.board));
            game.selectedSlot = -1;
            game.gameOver = false;
            game.winner = 0;
            game.currentPlayer = -1;

            if (!activeClient ||
                !NetworkClient_Connect(activeClient, player.serverIP, player.serverPort,
                                       player.username, &player))
            {
                settings.onlineState = ONLINE_STATE_ERROR;
                snprintf(settings.onlineError, sizeof(settings.onlineError),
                         "Connexion impossible: %s",
                         activeClient ? NetworkClient_GetError(activeClient) : "client absent");
                settings.onlineLastMatch = false;
                settings.targetScreen = SCREEN_HOME;
                settings.isTransitioning = true;
            }
            else if (!NetworkClient_JoinGame(activeClient))
            {
                settings.onlineState = ONLINE_STATE_ERROR;
                snprintf(settings.onlineError, sizeof(settings.onlineError),
                         "Matchmaking refuse: %s", NetworkClient_GetError(activeClient));
                settings.onlineLastMatch = false;
                settings.targetScreen = SCREEN_HOME;
                settings.isTransitioning = true;
            }
            else
            {
                settings.onlineState = ONLINE_STATE_WAITING;
                snprintf(settings.onlineStatus, sizeof(settings.onlineStatus),
                         "File d'attente sur %s:%d...", player.serverIP, player.serverPort);
            }
        }

        if (settings.onlineState == ONLINE_STATE_WAITING && activeClient)
        {
            bool stillWaiting = NetworkClient_WaitForGame(activeClient, &game);
            if (!stillWaiting)
            {
                NetworkState st = NetworkClient_GetState(activeClient);
                if (st == NET_IN_GAME)
                {
                    settings.onlineState = ONLINE_STATE_IN_GAME;
                    snprintf(settings.onlineStatus, sizeof(settings.onlineStatus),
                             "Adversaire trouve !");
                    settings.onlineMatchReady = true;
                }
                else if (st == NET_ERROR)
                {
                    settings.onlineState = ONLINE_STATE_ERROR;
                    snprintf(settings.onlineError, sizeof(settings.onlineError),
                             "Erreur lobby: %s", NetworkClient_GetError(activeClient));
                    settings.onlineLastMatch = false;
                    settings.targetScreen = SCREEN_HOME;
                    settings.isTransitioning = true;
                }
            }
        }

        if ((settings.onlineState == ONLINE_STATE_IN_GAME || settings.onlineMatchActive) && activeClient)
        {
            if (!NetworkClient_ProcessMessages(activeClient, &game, &player))
            {
                settings.onlineState = ONLINE_STATE_ERROR;
                snprintf(settings.onlineError, sizeof(settings.onlineError),
                         "Rupture réseau: %s", NetworkClient_GetError(activeClient));
                settings.onlineMatchActive = false;
                settings.onlineLastMatch = false;
                settings.targetScreen = SCREEN_HOME;
                settings.isTransitioning = true;
            }
        }

        if (activeClient && NetworkClient_GetState(activeClient) == NET_GAME_ENDED && settings.onlineMatchActive)
        {
            settings.onlineMatchActive = false;
            settings.onlineState = ONLINE_STATE_IDLE;
            snprintf(settings.onlineStatus, sizeof(settings.onlineStatus),
                     "Partie terminee");
            NetworkClient_Disconnect(activeClient);
        }
        
        // Gestion des transitions de page
        if (settings.isTransitioning)
        {
            settings.pageTransitionAlpha += GetFrameTime() * 5.0f; // Fade out rapide
            if (settings.pageTransitionAlpha >= 1.0f)
            {
                settings.pageTransitionAlpha = 1.0f;
                currentScreen = settings.targetScreen;
                settings.isTransitioning = false;
                settings.musicFadeTimer = 0.0f; // Reset le timer de fade in musique
            }
        }
        else if (settings.pageTransitionAlpha > 0.0f)
        {
            settings.pageTransitionAlpha -= GetFrameTime() * 5.0f; // Fade in rapide
            if (settings.pageTransitionAlpha < 0.0f)
                settings.pageTransitionAlpha = 0.0f;
        }
        
        // Gestion de la musique selon l'écran avec fade in
        if (audioAvailable && assets.musicLoaded && settings.musicEnabled)
        {
            // Sur HOME et SHOP : jouer lobby.mp3
            if (currentScreen == SCREEN_HOME || currentScreen == SCREEN_SHOP)
            {
                if (!IsMusicStreamPlaying(assets.lobbyMusic))
                {
                    StopMusicStream(assets.songMusic);
                    PlayMusicStream(assets.lobbyMusic);
                    settings.musicFadeTimer = 0.0f;
                }
                UpdateMusicStream(assets.lobbyMusic);
                
                // Fade in progressif sur 9 secondes
                if (settings.musicFadeTimer < 9.0f)
                {
                    settings.musicFadeTimer += GetFrameTime();
                    float fadeVolume = (settings.musicFadeTimer / 9.0f) * settings.musicVolume;
                    SetMusicVolume(assets.lobbyMusic, fadeVolume);
                }
                else
                {
                    SetMusicVolume(assets.lobbyMusic, settings.musicVolume);
                }
            }
            // Sur l'intro : arrêter toute musique
            else if (currentScreen == SCREEN_INTRO)
            {
                StopMusicStream(assets.lobbyMusic);
                StopMusicStream(assets.songMusic);
            }
            // Sur GAME, LOADING, VICTORY, GAMEOVER : jouer song.mp3
            else if (currentScreen == SCREEN_GAME || currentScreen == SCREEN_LOADING || 
                     currentScreen == SCREEN_VICTORY || currentScreen == SCREEN_GAMEOVER)
            {
                if (!IsMusicStreamPlaying(assets.songMusic))
                {
                    StopMusicStream(assets.lobbyMusic);
                    PlayMusicStream(assets.songMusic);
                    settings.musicFadeTimer = 0.0f;
                }
                UpdateMusicStream(assets.songMusic);
                
                // Fade in progressif sur 10 secondes
                if (settings.musicFadeTimer < 10.0f)
                {
                    settings.musicFadeTimer += GetFrameTime();
                    float fadeVolume = (settings.musicFadeTimer / 10.0f) * settings.musicVolume;
                    SetMusicVolume(assets.songMusic, fadeVolume);
                }
                else
                {
                    SetMusicVolume(assets.songMusic, settings.musicVolume);
                }
            }
            // Fallback pour les autres écrans
            else
            {
                if (IsMusicStreamPlaying(assets.lobbyMusic))
                {
                    UpdateMusicStream(assets.lobbyMusic);
                    if (settings.musicFadeTimer >= 9.0f)
                        SetMusicVolume(assets.lobbyMusic, settings.musicVolume);
                }
                if (IsMusicStreamPlaying(assets.songMusic))
                {
                    UpdateMusicStream(assets.songMusic);
                    if (settings.musicFadeTimer >= 10.0f)
                        SetMusicVolume(assets.songMusic, settings.musicVolume);
                }
            }
        }
        
        BeginDrawing();
        
            // Draw current screen
            if (currentScreen == SCREEN_INTRO)
            {
                // Écran d'intro - lecture de la vidéo
                ClearBackground(BLACK);
                
                if (assets.introLoaded)
                {
                    // Mettre à jour la vidéo avec deltaTime pour une meilleure synchronisation
                    UpdateMediaEx(&assets.introVideo, GetFrameTime());
                    
                    // Récupérer les propriétés de la vidéo
                    MediaProperties props = GetMediaProperties(assets.introVideo);
                    double currentPos = GetMediaPosition(assets.introVideo);
                    
                    // Afficher la vidéo en plein écran
                    Texture2D videoTexture = assets.introVideo.videoTexture;
                    
                    if (videoTexture.id > 0)
                    {
                        // Calculer le scaling pour remplir l'écran (cover mode)
                        float scaleX = (float)SCREEN_WIDTH / videoTexture.width;
                        float scaleY = (float)SCREEN_HEIGHT / videoTexture.height;
                        float scale = (scaleX > scaleY) ? scaleX : scaleY;
                        
                        int drawWidth = (int)(videoTexture.width * scale);
                        int drawHeight = (int)(videoTexture.height * scale);
                        int drawX = (SCREEN_WIDTH - drawWidth) / 2;
                        int drawY = (SCREEN_HEIGHT - drawHeight) / 2;
                        
                        // Calculer l'alpha pour fade in/out (2 secondes)
                        float videoAlpha = 1.0f;
                        float fadeDuration = 2.0f;
                        
                        // Fade in au début
                        if (currentPos < fadeDuration)
                        {
                            videoAlpha = (float)(currentPos / fadeDuration);
                        }
                        // Fade out à la fin
                        else if (currentPos > props.durationSec - fadeDuration)
                        {
                            videoAlpha = (float)((props.durationSec - currentPos) / fadeDuration);
                        }
                        
                        if (videoAlpha < 0.0f) videoAlpha = 0.0f;
                        if (videoAlpha > 1.0f) videoAlpha = 1.0f;
                        
                        DrawTexturePro(videoTexture,
                            (Rectangle){0, 0, (float)videoTexture.width, (float)videoTexture.height},
                            (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
                            (Vector2){0, 0}, 0.0f, 
                            (Color){255, 255, 255, (unsigned char)(255 * videoAlpha)});
                    }
                    
                    // Passer à l'écran d'accueil si la vidéo est terminée
                    if (currentPos >= props.durationSec - 0.1f)
                    {
                        currentScreen = SCREEN_HOME;
                        transitionAlpha = 0.0f;
                    }
                }
                else
                {
                    // Fallback si la vidéo n'a pas été chargée
                    DrawDoomText(assets.doomFont, assets.fontLoaded,
                                "NOOMETERNAL",
                                1600 / 2 - 300, 800 / 2 - 50, 96, ORANGE);
                }
                
                // Permettre de passer l'intro
                if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    currentScreen = SCREEN_HOME;
                    transitionAlpha = 0.0f;
                }
            }
            else switch (currentScreen)
            {
                case SCREEN_HOME:
                    // Gérer le fade in (4 secondes pour une transition plus douce)
                    if (transitionAlpha < 1.0f)
                    {
                        transitionAlpha += GetFrameTime() * 0.25f;  // Fade in sur 4 secondes
                        if (transitionAlpha > 1.0f) transitionAlpha = 1.0f;
                    }
                    
                    // Draw background for home screen
                    if (assets.backgroundLoaded) {
                        float scaleX = (float)SCREEN_WIDTH / assets.background.width;
                        float scaleY = (float)SCREEN_HEIGHT / assets.background.height;
                        float scale = (scaleX > scaleY) ? scaleX : scaleY;
                        
                        int drawWidth = (int)(assets.background.width * scale);
                        int drawHeight = (int)(assets.background.height * scale);
                        int drawX = (SCREEN_WIDTH - drawWidth) / 2;
                        int drawY = (SCREEN_HEIGHT - drawHeight) / 2;
                        
                        DrawTexturePro(assets.background,
                            (Rectangle){0, 0, (float)assets.background.width, (float)assets.background.height},
                            (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
                            (Vector2){0, 0}, 0.0f, 
                            (Color){255, 255, 255, (unsigned char)(255 * transitionAlpha)});
                        
                        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 
                            (Color){0, 0, 0, (unsigned char)(150 * transitionAlpha)});
                    } else {
                        ClearBackground((Color){20, 20, 30, 255});
                    }
                    
                    DrawHomeScreen(&assets, &player, &currentScreen, &loadingProgress, transitionAlpha, &settings);
                    
                    // Overlay noir qui se dissipe pour un fade in plus doux
                    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 
                        (Color){0, 0, 0, (unsigned char)(255 * (1.0f - transitionAlpha))});
                    
                    break;
                
                case SCREEN_SHOP:
                    // Draw background for shop screen
                    if (assets.backgroundLoaded) {
                        float scaleX = (float)SCREEN_WIDTH / assets.background.width;
                        float scaleY = (float)SCREEN_HEIGHT / assets.background.height;
                        float scale = (scaleX > scaleY) ? scaleX : scaleY;
                        
                        int drawWidth = (int)(assets.background.width * scale);
                        int drawHeight = (int)(assets.background.height * scale);
                        int drawX = (SCREEN_WIDTH - drawWidth) / 2;
                        int drawY = (SCREEN_HEIGHT - drawHeight) / 2;
                        
                        DrawTexturePro(assets.background,
                            (Rectangle){0, 0, (float)assets.background.width, (float)assets.background.height},
                            (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
                            (Vector2){0, 0}, 0.0f, WHITE);
                        
                        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 150});
                    } else {
                        ClearBackground((Color){20, 20, 30, 255});
                    }
                    
                    DrawShopScreen(&assets, &player, &currentScreen, coinOwned, coinPrices, &currentShopCoin, &settings);
                    break;
                
                case SCREEN_LOADING:
                    ClearBackground((Color){20, 20, 30, 255});
                    DrawLoadingScreen(&assets, &player, &currentScreen, &loadingProgress, &settings);
                    break;
                
                case SCREEN_GAME:
                {
                    DrawGameScreen(&assets, &player, &currentScreen, &game, &settings);

                    bool onlineSession = settings.onlineLastMatch;

                    if (!onlineSession && !game.gameOver && game.currentPlayer == -1) {
                        static float aiThinkTime = 0;
                        aiThinkTime += GetFrameTime();
                        if (aiThinkTime > 0.5f) {
                            AIPlayTurn(&game);
                            CheckGameOver(&game);
                            aiThinkTime = 0;
                        }
                    }

                    if (game.gameOver) {
                        if (onlineSession) {
                            currentScreen = (game.winner == 1) ? SCREEN_VICTORY : SCREEN_GAMEOVER;
                            settings.onlineLastMatch = false;
                        } else if (game.winner == 1) {
                            player.souls += 150;
                            player.xp += 200;
                            currentScreen = SCREEN_VICTORY;
                        } else if (game.winner == -1) {
                            currentScreen = SCREEN_GAMEOVER;
                        }
                    }
                }
                    break;
                
                case SCREEN_VICTORY:
                    DrawVictoryScreen(&assets, &player, &currentScreen, &loadingProgress, &settings);
                    break;
                
                case SCREEN_GAMEOVER:
                    DrawGameOverScreen(&assets, &player, &currentScreen, &loadingProgress, &settings);
                    break;
            }
            
            // === SETTINGS BUTTON (top-right) ===
            Vector2 mousePos = GetMousePosition();
            Rectangle settingsBtn = {1600 - 110, 15, 90, 90};
            
            if (assets.btnSettings.id > 0)
            {
                Color tint = CheckCollisionPointRec(mousePos, settingsBtn) ? 
                    (Color){255, 255, 255, (unsigned char)(255 * transitionAlpha)} : 
                    (Color){255, 255, 255, (unsigned char)(200 * transitionAlpha)};
                DrawTexturePro(
                    assets.btnSettings,
                    (Rectangle){0, 0, assets.btnSettings.width, assets.btnSettings.height},
                    settingsBtn,
                    (Vector2){0, 0},
                    0.0f,
                    tint);
            }
            else
            {
                // Fallback si l'image n'existe pas
                Color settingsColor = CheckCollisionPointRec(mousePos, settingsBtn) ? 
                    (Color){255, 165, 0, (unsigned char)(255 * transitionAlpha)} : 
                    (Color){255, 200, 0, (unsigned char)(255 * transitionAlpha)};
                DrawCircle(settingsBtn.x + 45, settingsBtn.y + 45, 40, 
                    (Color){20, 20, 30, (unsigned char)(230 * transitionAlpha)});
                DrawCircle(settingsBtn.x + 45, settingsBtn.y + 45, 30, settingsColor);
            }
            
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, settingsBtn))
            {
                showSettings = !showSettings;
            }
            
            // === SETTINGS PANEL ===
            if (showSettings)
            {
                int panelW = 500;
                int panelH = 450;
                int panelX = (1600 - panelW) / 2;
                int panelY = (800 - panelH) / 2;
                
                // Background overlay
                DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 180});
                
                // Panel
                DrawRectangle(panelX, panelY, panelW, panelH, (Color){15, 5, 5, 250});
                DrawRectangleGradientV(panelX, panelY, panelW, panelH,
                                      (Color){40, 10, 0, 230}, (Color){10, 5, 5, 250});
                DrawRectangleLinesEx((Rectangle){panelX, panelY, panelW, panelH}, 4, (Color){150, 0, 0, 255});
                
                // Title
                if (assets.eternalFontLoaded)
                {
                    DrawTextEx(assets.eternalFont, "SETTINGS",
                              (Vector2){panelX + panelW / 2 - 100, panelY + 20}, 42, 2.1f, (Color){200, 50, 50, 255});
                }
                else
                {
                    DrawDoomText(assets.doomFont, assets.fontLoaded, "SETTINGS",
                                panelX + panelW / 2 - 100, panelY + 20, 42, (Color){200, 50, 50, 255});
                }
                
                // Music Volume
                if (assets.eternalFontLoaded)
                {
                    DrawTextEx(assets.eternalFont, "MUSIC VOLUME",
                              (Vector2){panelX + 30, panelY + 100}, 28, 1.4f, (Color){200, 200, 200, 255});
                }
                else
                {
                    DrawDoomText(assets.doomFont, assets.fontLoaded, "MUSIC VOLUME",
                                panelX + 30, panelY + 100, 28, (Color){200, 200, 200, 255});
                }
                
                Rectangle musicSlider = {panelX + 30, panelY + 140, panelW - 60, 30};
                DrawRectangle(musicSlider.x, musicSlider.y, musicSlider.width, musicSlider.height, (Color){40, 0, 0, 255});
                
                // Dégradé de rouge en fonction du pourcentage
                int fillWidth = (int)(musicSlider.width * settings.musicVolume);
                for (int i = 0; i < fillWidth; i++)
                {
                    float ratio = (float)i / musicSlider.width;
                    Color gradientColor = (Color){
                        (unsigned char)(150 + ratio * 105),
                        0,
                        0,
                        255
                    };
                    DrawRectangle(musicSlider.x + i, musicSlider.y, 1, musicSlider.height, gradientColor);
                }
                
                DrawRectangleLinesEx(musicSlider, 3, (Color){150, 0, 0, 255});
                
                if (CheckCollisionPointRec(mousePos, musicSlider) && IsMouseButtonDown(MOUSE_LEFT_BUTTON))
                {
                    settings.musicVolume = (mousePos.x - musicSlider.x) / musicSlider.width;
                    if (settings.musicVolume < 0.0f) settings.musicVolume = 0.0f;
                    if (settings.musicVolume > 1.0f) settings.musicVolume = 1.0f;
                }
                
                if (assets.eternalFontLoaded)
                {
                    DrawTextEx(assets.eternalFont, TextFormat("%.0f%%", settings.musicVolume * 100),
                              (Vector2){panelX + panelW - 80, panelY + 142}, 26, 1.3f, (Color){255, 100, 100, 255});
                }
                else
                {
                    DrawDoomText(assets.doomFont, assets.fontLoaded, TextFormat("%.0f%%", settings.musicVolume * 100),
                                panelX + panelW - 80, panelY + 142, 26, (Color){255, 100, 100, 255});
                }
                
                // SFX Volume
                if (assets.eternalFontLoaded)
                {
                    DrawTextEx(assets.eternalFont, "SFX VOLUME",
                              (Vector2){panelX + 30, panelY + 200}, 28, 1.4f, (Color){200, 200, 200, 255});
                }
                else
                {
                    DrawDoomText(assets.doomFont, assets.fontLoaded, "SFX VOLUME",
                                panelX + 30, panelY + 200, 28, (Color){200, 200, 200, 255});
                }
                
                Rectangle sfxSlider = {panelX + 30, panelY + 240, panelW - 60, 30};
                DrawRectangle(sfxSlider.x, sfxSlider.y, sfxSlider.width, sfxSlider.height, (Color){40, 0, 0, 255});
                
                // Dégradé de rouge en fonction du pourcentage
                int sfxFillWidth = (int)(sfxSlider.width * settings.sfxVolume);
                for (int i = 0; i < sfxFillWidth; i++)
                {
                    float ratio = (float)i / sfxSlider.width;
                    Color gradientColor = (Color){
                        (unsigned char)(150 + ratio * 105),
                        0,
                        0,
                        255
                    };
                    DrawRectangle(sfxSlider.x + i, sfxSlider.y, 1, sfxSlider.height, gradientColor);
                }
                
                DrawRectangleLinesEx(sfxSlider, 3, (Color){150, 0, 0, 255});
                
                if (CheckCollisionPointRec(mousePos, sfxSlider) && IsMouseButtonDown(MOUSE_LEFT_BUTTON))
                {
                    settings.sfxVolume = (mousePos.x - sfxSlider.x) / sfxSlider.width;
                    if (settings.sfxVolume < 0.0f) settings.sfxVolume = 0.0f;
                    if (settings.sfxVolume > 1.0f) settings.sfxVolume = 1.0f;
                }
                
                if (assets.eternalFontLoaded)
                {
                    DrawTextEx(assets.eternalFont, TextFormat("%.0f%%", settings.sfxVolume * 100),
                              (Vector2){panelX + panelW - 80, panelY + 242}, 26, 1.3f, (Color){255, 100, 100, 255});
                }
                else
                {
                    DrawDoomText(assets.doomFont, assets.fontLoaded, TextFormat("%.0f%%", settings.sfxVolume * 100),
                                panelX + panelW - 80, panelY + 242, 26, (Color){255, 100, 100, 255});
                }
                
                // Music Toggle
                Rectangle musicToggle = {panelX + 30, panelY + 300, 50, 30};
                DrawRectangle(musicToggle.x, musicToggle.y, musicToggle.width, musicToggle.height,
                             settings.musicEnabled ? (Color){0, 150, 0, 255} : (Color){100, 0, 0, 255});
                DrawRectangleLinesEx(musicToggle, 3, (Color){150, 0, 0, 255});
                
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, musicToggle))
                {
                    settings.musicEnabled = !settings.musicEnabled;
                    if (audioAvailable && assets.musicLoaded)
                    {
                        if (settings.musicEnabled)
                        {
                            ResumeMusicStream(assets.lobbyMusic);
                            ResumeMusicStream(assets.songMusic);
                        }
                        else
                        {
                            PauseMusicStream(assets.lobbyMusic);
                            PauseMusicStream(assets.songMusic);
                        }
                    }
                }
                
                if (assets.eternalFontLoaded)
                {
                    DrawTextEx(assets.eternalFont,
                              settings.musicEnabled ? "MUSIC: ON" : "MUSIC: OFF",
                              (Vector2){panelX + 90, panelY + 303}, 26, 1.3f, (Color){200, 200, 200, 255});
                }
                else
                {
                    DrawDoomText(assets.doomFont, assets.fontLoaded,
                                settings.musicEnabled ? "MUSIC: ON" : "MUSIC: OFF",
                                panelX + 90, panelY + 303, 26, (Color){200, 200, 200, 255});
                }
                
                // Show FPS Toggle
                Rectangle fpsToggle = {panelX + 30, panelY + 350, 50, 30};
                DrawRectangle(fpsToggle.x, fpsToggle.y, fpsToggle.width, fpsToggle.height,
                             settings.showFPS ? (Color){0, 150, 0, 255} : (Color){100, 0, 0, 255});
                DrawRectangleLinesEx(fpsToggle, 3, (Color){150, 0, 0, 255});
                
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, fpsToggle))
                {
                    settings.showFPS = !settings.showFPS;
                }
                
                if (assets.eternalFontLoaded)
                {
                    DrawTextEx(assets.eternalFont,
                              settings.showFPS ? "SHOW FPS: ON" : "SHOW FPS: OFF",
                              (Vector2){panelX + 90, panelY + 353}, 26, 1.3f, (Color){200, 200, 200, 255});
                }
                else
                {
                    DrawDoomText(assets.doomFont, assets.fontLoaded,
                                settings.showFPS ? "SHOW FPS: ON" : "SHOW FPS: OFF",
                                panelX + 90, panelY + 353, 26, (Color){200, 200, 200, 255});
                }
            }
            
            // Show FPS if enabled
            if (settings.showFPS)
            {
                DrawDoomText(assets.doomFont, assets.fontLoaded, TextFormat("FPS: %d", GetFPS()),
                            10, 10, 24, GREEN);
            }
            
            // Overlay de transition entre les pages
            if (settings.pageTransitionAlpha > 0.0f)
            {
                DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 
                    (Color){0, 0, 0, (unsigned char)(255 * settings.pageTransitionAlpha)});
            }

        EndDrawing();
    }

    if (settings.netClient)
    {
        NetworkClient_Disconnect(settings.netClient);
    }

    // Sauvegarder la configuration avant de quitter
    config.musicVolume = settings.musicVolume;
    config.sfxVolume = settings.sfxVolume;
    config.showFPS = settings.showFPS;
    config.musicEnabled = settings.musicEnabled;
    
    config.playerLevel = player.level;
    config.playerXP = player.xp;
    config.playerMaxXP = player.maxXP;
    config.playerSouls = player.souls;
    config.selectedCoin = player.selectedCoin;
    strncpy(config.playerName, player.name, sizeof(config.playerName) - 1);
    strncpy(config.serverIP, player.serverIP, sizeof(config.serverIP) - 1);
    config.serverPort = player.serverPort;
    // Do not save the randomized username back to config
    // strncpy(config.username, player.username, sizeof(config.username) - 1);
    
    for (int i = 0; i < 6; i++)
        config.coinOwned[i] = coinOwned[i];
    
    SaveConfig(&config, CONFIG_FILE);

    UnloadAssets(&assets);
    if (audioAvailable)
    {
        CloseAudioDevice();
    }
    CloseWindow();

    return 0;
}
