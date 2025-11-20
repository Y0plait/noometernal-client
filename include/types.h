#ifndef TYPES_H
#define TYPES_H

#include "raylib.h"
#include "../lib/raylib-media/src/raymedia.h"

// ===== GAME SCREENS =====
typedef enum {
    SCREEN_INTRO,
    SCREEN_HOME,
    SCREEN_SHOP,
    SCREEN_LOADING,
    SCREEN_GAME,
    SCREEN_VICTORY,
    SCREEN_GAMEOVER
} GameScreen;

// ===== PLAYER DATA =====
typedef struct {
    char name[32];
    int level;
    int xp;
    int maxXP;
    int souls;
    int selectedCoin;
    char serverIP[64];
    char username[32];
} PlayerData;

// ===== GAME STATE =====
typedef struct {
    int board[12];           // 0 = vide, 1-5 = coin du joueur, -1 à -5 = coin de l'IA
    int currentPlayer;       // 1 = joueur, -1 = IA
    bool gameOver;
    int winner;              // 1 = joueur, -1 = IA, 0 = en cours
    int selectedSlot;        // slot sélectionné par le joueur (-1 si aucun)
} GameState;

// ===== GAME SETTINGS =====
typedef struct {
    float musicVolume;
    float sfxVolume;
    bool showFPS;
    bool musicEnabled;
    float pageTransitionAlpha;
    bool isTransitioning;
    GameScreen targetScreen;
    float musicFadeTimer;
} GameSettings;

// ===== ASSETS =====
typedef struct {
    Texture2D background;
    Texture2D gameBackground;
    Texture2D btnShop;
    Texture2D btnPlay;
    Texture2D btnBack;
    Texture2D btnBuy;
    Texture2D btnSkin;
    Texture2D btnCancel;
    Texture2D btnContinue;
    Texture2D btnRetry;
    Texture2D btnMenu;
    Texture2D btnRestart;
    Texture2D btnSettings;
    Texture2D slotTexture;
    Texture2D coinTextures[6];
    MediaStream introVideo;
    Font doomFont;
    Font eternalFont;
    Music lobbyMusic;
    Music songMusic;
    bool backgroundLoaded;
    bool fontLoaded;
    bool eternalFontLoaded;
    bool musicLoaded;
    bool introLoaded;
} Assets;

#endif // TYPES_H
