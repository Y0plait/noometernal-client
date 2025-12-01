#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include "raylib.h"
#include "../lib/raylib-media/src/raymedia.h"

struct NetworkClient;  /**< Forward declaration of the network client context. */

/**
 * @brief Runtime state for online matchmaking/connection.
 */
typedef enum {
    ONLINE_STATE_IDLE = 0,       /**< No online activity in progress. */
    ONLINE_STATE_CONNECTING,     /**< Establishing the EMAP connection. */
    ONLINE_STATE_WAITING,        /**< Connected and waiting for an opponent. */
    ONLINE_STATE_IN_GAME,        /**< Match in progress. */
    ONLINE_STATE_ERROR           /**< A network error occurred. */
} OnlineState;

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
    int level;
    int xp;
    int maxXP;
    int souls;
    int selectedCoin;
    char serverIP[64];
    char username[32];
    int serverPort;
    bool ownedSkins[6];
    bool profileReady;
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
    struct NetworkClient *netClient;  /**< Active EMAP client (NULL if offline). */
    OnlineState onlineState;          /**< High-level matchmaking state. */
    bool onlineMatchRequested;        /**< Flag raised when a new online match is requested. */
    bool onlineMatchActive;           /**< True while a network match is active/in progress. */
    bool onlineMatchReady;            /**< Signals that the match is ready and the game screen can start. */
    bool onlineMatchCancelRequested;  /**< User-requested cancellation while connecting/waiting. */
    bool onlineConnectOnly;           /**< If true, only connect to fetch info, do not join game. */
    char onlineStatus[128];           /**< Human-readable status shown on loading/game screens. */
    char onlineError[256];            /**< Last fatal network error description (if any). */
    bool onlineLastMatch;             /**< True when the current/last session was online (used for post-match routing). */
} GameSettings;

// ===== ASSETS =====
/**
 * @brief Aggregates all globally shared game assets, such as textures, fonts, music, and loading state flags.
 * @struct Assets
 * @var Assets::background Texture used for the main application backdrop.
 * @var Assets::gameBackground Texture covering the gameplay scene.
 * @var Assets::btnShop Texture for the shop button.
 * @var Assets::btnPlay Texture for the play button.
 * @var Assets::btnBack Texture for the back navigation button.
 * @var Assets::btnBuy Texture for purchase confirmations.
 * @var Assets::btnSkin Texture for skin selection controls.
 * @var Assets::btnCancel Texture for cancel actions.
 * @var Assets::btnContinue Texture for continuing progress.
 * @var Assets::btnRetry Texture for replaying a level.
 * @var Assets::btnMenu Texture for menu access.
 * @var Assets::btnRestart Texture for restarting sessions.
 * @var Assets::btnSettings Texture for configuration toggles.
 * @var Assets::slotTexture Texture applied to inventory or selection slots.
 * @var Assets::coinTextures Array of coin textures, typically representing different denominations.
 * @var Assets::introVideo Media stream for the initial animated introduction.
 * @var Assets::doomFont Font used for primary UI styling.
 * @var Assets::eternalFont Secondary font for themed text.
 * @var Assets::lobbyMusic Looping music for the lobby area.
 * @var Assets::songMusic Background track used during gameplay.
 * @var Assets::backgroundLoaded Flag indicating whether background assets are ready.
 * @var Assets::fontLoaded Flag indicating whether the primary font has been loaded.
 * @var Assets::eternalFontLoaded Flag for the themed font readiness.
 * @var Assets::musicLoaded Flag confirming that music assets are available.
 * @var Assets::introLoaded Flag that tracks whether the intro video has been loaded.
 */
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
