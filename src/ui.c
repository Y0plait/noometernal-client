#include "ui.h"
#include "game_logic.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

void DrawDoomText(Font font, bool fontLoaded, const char* text, int x, int y, int fontSize, Color color) {
    if (fontLoaded) {
        DrawTextEx(font, text, (Vector2){x, y}, fontSize, fontSize * 0.05f, color);
    } else {
        DrawText(text, x, y, fontSize, color);
    }
}

void LoadAssets(Assets* assets) {
    assets->backgroundLoaded = false;
    assets->fontLoaded = false;

    if (FileExists("assets/doom_eternal_tower.png")) {
        assets->background = LoadTexture("assets/doom_eternal_tower.png");
        assets->backgroundLoaded = true;
    }

    if (FileExists("assets/SHOP.png")) assets->btnShop = LoadTexture("assets/SHOP.png");
    if (FileExists("assets/PLAY.png")) assets->btnPlay = LoadTexture("assets/PLAY.png");
    if (FileExists("assets/BACK.png")) assets->btnBack = LoadTexture("assets/BACK.png");
    if (FileExists("assets/BUY.png")) assets->btnBuy = LoadTexture("assets/BUY.png");
    if (FileExists("assets/SKIN.png")) assets->btnSkin = LoadTexture("assets/SKIN.png");
    if (FileExists("assets/CANCEL.png")) assets->btnCancel = LoadTexture("assets/CANCEL.png");
    if (FileExists("assets/CONTINUE.png")) assets->btnContinue = LoadTexture("assets/CONTINUE.png");
    if (FileExists("assets/RETRY.png")) assets->btnRetry = LoadTexture("assets/RETRY.png");
    if (FileExists("assets/MENU.png")) assets->btnMenu = LoadTexture("assets/MENU.png");
    if (FileExists("assets/RESTART.png")) assets->btnRestart = LoadTexture("assets/RESTART.png");

    for (int i = 0; i < 6; i++) {
        char path[64];
        snprintf(path, sizeof(path), "assets/Coin%d.png", i + 1);
        if (FileExists(path))
            assets->coinTextures[i] = LoadTexture(path);
    }

    if (FileExists("assets/AmazDooMLeft.ttf")) {
        assets->doomFont = LoadFontEx("assets/AmazDooMLeft.ttf", 128, 0, 0);
        assets->fontLoaded = true;
        SetTextureFilter(assets->doomFont.texture, TEXTURE_FILTER_BILINEAR);
    }
}

void UnloadAssets(Assets* assets) {
    if (assets->backgroundLoaded) UnloadTexture(assets->background);
    if (assets->fontLoaded) UnloadFont(assets->doomFont);

    if (assets->btnShop.id > 0) UnloadTexture(assets->btnShop);
    if (assets->btnPlay.id > 0) UnloadTexture(assets->btnPlay);
    if (assets->btnBack.id > 0) UnloadTexture(assets->btnBack);
    if (assets->btnBuy.id > 0) UnloadTexture(assets->btnBuy);
    if (assets->btnSkin.id > 0) UnloadTexture(assets->btnSkin);
    if (assets->btnCancel.id > 0) UnloadTexture(assets->btnCancel);
    if (assets->btnContinue.id > 0) UnloadTexture(assets->btnContinue);
    if (assets->btnRetry.id > 0) UnloadTexture(assets->btnRetry);
    if (assets->btnMenu.id > 0) UnloadTexture(assets->btnMenu);
    if (assets->btnRestart.id > 0) UnloadTexture(assets->btnRestart);

    for (int i = 0; i < 6; i++)
        if (assets->coinTextures[i].id > 0)
            UnloadTexture(assets->coinTextures[i]);
}


/* ============================================================
   ====================== HOME SCREEN FIX ======================
   ============================================================ */

void DrawHomeScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, float* loadingProgress) {

    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 100});

    // Player card
    int cardW = 380;
    int cardH = 190;
    DrawRectangle(20, 20, cardW, cardH, (Color){0, 0, 0, 200});
    DrawRectangleLinesEx((Rectangle){20, 20, cardW, cardH}, 3, ORANGE);

    DrawDoomText(assets->doomFont, assets->fontLoaded, player->name, 35, 35, 42, ORANGE);
    DrawDoomText(assets->doomFont, assets->fontLoaded, TextFormat("LEVEL %d", player->level), 35, 90, 28, WHITE);

    DrawRectangle(35, 135, 300, 28, (Color){40, 0, 0, 255});
    float xpPercent = (float)player->xp / player->maxXP;
    DrawRectangle(35, 135, (int)(300 * xpPercent), 28, ORANGE);
    DrawRectangleLinesEx((Rectangle){35, 135, 300, 28}, 2, ORANGE);

    DrawDoomText(assets->doomFont, assets->fontLoaded, TextFormat("%d / %d XP", player->xp, player->maxXP), 40, 138, 20, WHITE);
    DrawDoomText(assets->doomFont, assets->fontLoaded, TextFormat("SOULS: %d", player->souls), 35, 165, 30, GOLD);

    Vector2 mp = GetMousePosition();


    /* === Uniform Buttons === */

    int btnWidth  = 500;
    int btnHeight = 200;
    int padding   = 40;


    // SHOP bottom-left
    Rectangle shopBtn = {
        padding,
        800 - btnHeight - padding,
        btnWidth,
        btnHeight
    };

    // PLAY bottom-right
    Rectangle playBtn = {
        1600 - btnWidth - padding,
        800 - btnHeight - padding,
        btnWidth,
        btnHeight
    };

    // DRAW SHOP
    if (assets->btnShop.id) {
        DrawTexturePro(
            assets->btnShop,
            (Rectangle){0, 0, assets->btnShop.width, assets->btnShop.height},
            shopBtn,
            (Vector2){0,0},
            0,
            WHITE
        );
    } else {
        DrawRectangleLinesEx(shopBtn, 3, GOLD);
        DrawDoomText(assets->doomFont, assets->fontLoaded, "SHOP",
                      shopBtn.x + btnWidth/2 - 60,
                      shopBtn.y + btnHeight/2 - 25,
                      50, GOLD);
    }

    // DRAW PLAY
    if (assets->btnPlay.id) {
        DrawTexturePro(
            assets->btnPlay,
            (Rectangle){0,0,assets->btnPlay.width, assets->btnPlay.height},
            playBtn,
            (Vector2){0,0},
            0,
            WHITE
        );
    } else {
        DrawRectangleLinesEx(playBtn, 4, ORANGE);
        DrawDoomText(assets->doomFont, assets->fontLoaded, "PLAY",
                      playBtn.x + btnWidth/2 - 70,
                      playBtn.y + btnHeight/2 - 30,
                      60, ORANGE);
    }

    // INTERACTIONS
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, playBtn)) {
        *currentScreen = SCREEN_LOADING;
        *loadingProgress = 0.0f;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, shopBtn)) {
        *currentScreen = SCREEN_SHOP;
    }
}
/* ============================================================
   ========================= SHOP SCREEN =======================
   ============================================================ */

void DrawShopScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, bool coinOwned[6], int coinPrices[6]) {

    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 120});

    DrawDoomText(assets->doomFont, assets->fontLoaded, "DEMON COIN SKINS", 1600/2 - 300, 40, 60, ORANGE);
    DrawDoomText(assets->doomFont, assets->fontLoaded, TextFormat("SOULS: %d", player->souls), 1600 - 260, 50, 36, GOLD);

    int coinSize = 300;
    int buttonWidth = 260;
    int buttonHeight = 100;
    int spacingX = 380;
    int spacingY = 290;
    int startX = 1600/2 - spacingX;
    int startY = 150;

    Vector2 mp = GetMousePosition();

    for (int i = 0; i < 6; i++) {

        int col = i % 3;
        int row = i / 3;
        int x = startX + col * spacingX;
        int y = startY + row * spacingY;

        DrawTexturePro(
            assets->coinTextures[i],
            (Rectangle){0, 0, assets->coinTextures[i].width, assets->coinTextures[i].height},
            (Rectangle){x - coinSize/2, y - coinSize/2, coinSize, coinSize},
            (Vector2){0,0},
            0,
            WHITE
        );

        Rectangle btn = {x - buttonWidth/2, y + coinSize/2 + 20, buttonWidth, buttonHeight};

        if (coinOwned[i]) {

            if (player->selectedCoin == i) {
                DrawDoomText(assets->doomFont, assets->fontLoaded, "EQUIPPED",
                             x - 80, y + coinSize/2 + 140, 34, GREEN);
            }
            else {
                if (assets->btnSkin.id)
                    DrawTexturePro(assets->btnSkin,
                        (Rectangle){0,0,assets->btnSkin.width,assets->btnSkin.height},
                        btn, (Vector2){0,0}, 0, WHITE);

                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, btn))
                    player->selectedCoin = i;
            }
        }
        else {

            Color tint = player->souls >= coinPrices[i] ? WHITE : (Color){120,120,120,255};

            if (assets->btnBuy.id)
                DrawTexturePro(
                    assets->btnBuy,
                    (Rectangle){0,0,assets->btnBuy.width,assets->btnBuy.height},
                    btn,
                    (Vector2){0,0},
                    0,
                    tint
                );

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(mp, btn) &&
                player->souls >= coinPrices[i]
            ) {
                player->souls -= coinPrices[i];
                coinOwned[i] = true;
                player->selectedCoin = i;
            }

            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         TextFormat("%d", coinPrices[i]),
                         x - 20, y + coinSize/2 + 145, 36, GOLD);
        }
    }

    Rectangle backB = {40, 800 - 150, 300, 130};

    if (assets->btnBack.id)
        DrawTexturePro(
            assets->btnBack,
            (Rectangle){0, 0, assets->btnBack.width, assets->btnBack.height},
            backB,
            (Vector2){0, 0},
            0,
            WHITE
        );

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), backB))
        *currentScreen = SCREEN_HOME;
}


/* ============================================================
   ======================== LOADING SCREEN =====================
   ============================================================ */

void DrawLoadingScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, float* loadingProgress) {

    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 180});

    int centerX = 1600 / 2;
    int centerY = 800 / 2 - 60;

    DrawCircle(centerX, centerY, 180, (Color){60, 30, 20, 220});
    DrawRing((Vector2){centerX, centerY}, 173, 187, 0, 360, 64, ORANGE);

    for (int i = 0; i < 12; i++) {
        float angle = i * 30.0f + GetTime() * 50;
        float rad = angle * DEG2RAD;
        int rx = centerX + (int)(195 * cosf(rad));
        int ry = centerY + (int)(195 * sinf(rad));
        DrawCircle(rx, ry, 6, (Color){255, 69, 0, (unsigned char)(200 - i * 15)});
    }

    if (assets->coinTextures[player->selectedCoin].id > 0) {

        int coinDisplaySize = 300;
        float scale = (float)coinDisplaySize /
                      fmaxf(assets->coinTextures[player->selectedCoin].width,
                            assets->coinTextures[player->selectedCoin].height);

        int drawWidth = (int)(assets->coinTextures[player->selectedCoin].width * scale);
        int drawHeight = (int)(assets->coinTextures[player->selectedCoin].height * scale);

        DrawTexturePro(
            assets->coinTextures[player->selectedCoin],
            (Rectangle){0, 0, assets->coinTextures[player->selectedCoin].width,
                        assets->coinTextures[player->selectedCoin].height},
            (Rectangle){centerX - drawWidth/2, centerY - drawHeight/2, drawWidth, drawHeight},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }

    *loadingProgress += 0.008f;
    if (*loadingProgress > 1.0f) *loadingProgress = 1.0f;

    int barWidth = 500;
    int barHeight = 35;
    int barX = (1600 - barWidth) / 2;
    int barY = 800 / 2 + 120;

    DrawRectangle(barX, barY, barWidth, barHeight, (Color){40, 0, 0, 255});
    DrawRectangle(barX, barY, (int)(barWidth * (*loadingProgress)), barHeight, ORANGE);
    DrawRectangleLinesEx((Rectangle){barX, barY, barWidth, barHeight}, 3, ORANGE);

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "LOADING...", (1600 - 200) / 2, barY - 50, 32, ORANGE);

    if (*loadingProgress >= 1.0f) {
        *currentScreen = SCREEN_GAME;
    }

    Vector2 mousePos = GetMousePosition();
    Rectangle cancelBtnRect = {30, 800 - 130, 260, 100};

    if (assets->btnCancel.id > 0) {

        DrawTexturePro(
            assets->btnCancel,
            (Rectangle){0, 0, assets->btnCancel.width, assets->btnCancel.height},
            cancelBtnRect,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, cancelBtnRect)) {
            *currentScreen = SCREEN_HOME;
        }
    }
}
/* ============================================================
   ========================= GAME SCREEN =======================
   ============================================================ */

void DrawGameScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, GameState* game) {

    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 50});
    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "COIN STRIP ARENA",
                 (1600 - 500) / 2, 25, 48, ORANGE);

    int boardY = 200;
    int slotSize = 100;
    int slotSpacing = 10;
    int totalWidth = 12 * slotSize + 11 * slotSpacing;
    int startX = (1600 - totalWidth) / 2;

    Vector2 mp = GetMousePosition();

    for (int i = 0; i < 12; i++) {

        int x = startX + i * (slotSize + slotSpacing);

        Color slotColor = (game->selectedSlot == i)
            ? (Color){100, 50, 0, 255}
            : (Color){20, 20, 30, 255};

        DrawRectangle(x, boardY, slotSize, slotSize, slotColor);
        DrawRectangleLinesEx((Rectangle){x, boardY, slotSize, slotSize}, 2, (Color){100, 50, 50, 255});

        Rectangle slotRect = {x, boardY, slotSize, slotSize};
        bool isHovered = CheckCollisionPointRec(mp, slotRect);

        if (isHovered && !game->gameOver)
            DrawRectangleLinesEx(slotRect, 3, ORANGE);

        if (isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            !game->gameOver && game->currentPlayer == 1)
        {
            if (game->selectedSlot == -1) {
                if (game->board[i] != 0)
                    game->selectedSlot = i;
            }
            else {
                if (MakeMove(game, game->selectedSlot, i)) {
                    game->selectedSlot = -1;
                    CheckGameOver(game);
                }
                else if (game->board[i] != 0)
                    game->selectedSlot = i;
                else
                    game->selectedSlot = -1;
            }
        }

        if (game->board[i] != 0) {

            int coinIndex = abs(game->board[i]) - 1;

            if (coinIndex >= 0 && coinIndex < 6 &&
                assets->coinTextures[player->selectedCoin].id > 0)
            {
                float coinSize = 80;
                DrawTexturePro(
                    assets->coinTextures[player->selectedCoin],
                    (Rectangle){0, 0,
                                assets->coinTextures[player->selectedCoin].width,
                                assets->coinTextures[player->selectedCoin].height},
                    (Rectangle){x + slotSize/2 - coinSize/2,
                                boardY + slotSize/2 - coinSize/2,
                                coinSize, coinSize},
                    (Vector2){0, 0},
                    0.0f,
                    WHITE
                );
            }
        }
    }

    if (!game->gameOver) {

        if (game->currentPlayer == 1)
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "YOUR TURN - Click a coin, then click an empty slot to the left",
                         50, 350, 22, WHITE);
        else
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "AI THINKING...",
                         50, 350, 32, ORANGE);
    }
    else {

        if (game->winner == 1)
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "VICTORY!", (1600 - 200) / 2, 350, 48, GREEN);
        else
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "DEFEAT!", (1600 - 200) / 2, 350, 48, RED);
    }

    Vector2 mousePos = GetMousePosition();

    Rectangle restartBtnRect = {1600/2 - 150, 800 - 130, 300, 110};

    if (assets->btnRestart.id > 0) {

        DrawTexturePro(
            assets->btnRestart,
            (Rectangle){0, 0, assets->btnRestart.width, assets->btnRestart.height},
            restartBtnRect,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, restartBtnRect))
        {
            ResetGame(game);
        }
    }

    Rectangle menuBtnRect = {1600 - 330, 800 - 130, 300, 110};

    if (assets->btnMenu.id > 0) {

        DrawTexturePro(
            assets->btnMenu,
            (Rectangle){0, 0, assets->btnMenu.width, assets->btnMenu.height},
            menuBtnRect,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, menuBtnRect))
        {
            *currentScreen = SCREEN_HOME;
        }
    }
}


/* ============================================================
   ======================== VICTORY SCREEN =====================
   ============================================================ */

void DrawVictoryScreen(Assets* assets, GameScreen* currentScreen, float* loadingProgress) {

    DrawRectangle(0, 0, 1600, 800, (Color){255, 100, 0, 30});
    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "VICTORY",
                 (1600 - 400) / 2, 80, 100, GOLD);

    int centerX = 1600 / 2;
    int centerY = 300;

    DrawCircle(centerX, centerY, 80, (Color){255, 200, 0, 200});
    DrawRing((Vector2){centerX, centerY}, 75, 85, 0, 360, 64, ORANGE);

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "SOULS EARNED: +150",
                 centerX - 150, 420, 28, GOLD);

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "XP GAINED: +200",
                 centerX - 120, 455, 28, ORANGE);

    Vector2 mousePos = GetMousePosition();

    Rectangle continueBtnRect = {1600 - 290, 800 - 130, 260, 100};

    if (assets->btnContinue.id > 0) {

        DrawTexturePro(
            assets->btnContinue,
            (Rectangle){0, 0, assets->btnContinue.width, assets->btnContinue.height},
            continueBtnRect,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, continueBtnRect))
        {
            *currentScreen = SCREEN_HOME;
        }
    }

    Rectangle retryBtnRect = {30, 800 - 130, 260, 100};

    if (assets->btnRetry.id > 0) {

        DrawTexturePro(
            assets->btnRetry,
            (Rectangle){0, 0, assets->btnRetry.width, assets->btnRetry.height},
            retryBtnRect,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, retryBtnRect))
        {
            *currentScreen = SCREEN_LOADING;
            *loadingProgress = 0.0f;
        }
    }
}


/* ============================================================
   ======================== GAME OVER SCREEN ===================
   ============================================================ */

void DrawGameOverScreen(Assets* assets, GameScreen* currentScreen, float* loadingProgress) {

    DrawRectangle(0, 0, 1600, 800, (Color){30, 0, 0, 100});
    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "GAME OVER",
                 (1600 - 450) / 2, 100, 90, (Color){150, 0, 0, 255});

    int centerX = 1600 / 2;
    int centerY = 320;

    DrawCircle(centerX, centerY, 70, (Color){80, 0, 0, 200});
    DrawRing((Vector2){centerX, centerY}, 65, 75, 0, 360, 64, (Color){150, 50, 50, 255});

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "TIME SURVIVED: 2:34",
                 centerX - 150, 420, 26, (Color){200, 100, 100, 255});

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "FINAL SCORE: 850",
                 centerX - 120, 455, 26, (Color){200, 100, 100, 255});

    Vector2 mousePos = GetMousePosition();

    Rectangle retryBtnRect = {1600 - 290, 800 - 130, 260, 100};

    if (assets->btnRetry.id > 0) {

        DrawTexturePro(
            assets->btnRetry,
            (Rectangle){0, 0, assets->btnRetry.width, assets->btnRetry.height},
            retryBtnRect,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, retryBtnRect))
        {
            *currentScreen = SCREEN_LOADING;
            *loadingProgress = 0.0f;
        }
    }

    Rectangle menuBtnRect = {30, 800 - 130, 260, 100};

    if (assets->btnMenu.id > 0) {

        DrawTexturePro(
            assets->btnMenu,
            (Rectangle){0, 0, assets->btnMenu.width, assets->btnMenu.height},
            menuBtnRect,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, menuBtnRect))
        {
            *currentScreen = SCREEN_HOME;
        }
    }
}
