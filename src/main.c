#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include <stdio.h>
#include <string.h>

#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 800

typedef enum
{
    SCREEN_HOME,
    SCREEN_SHOP,
    SCREEN_LOADING,
    SCREEN_GAME,
    SCREEN_VICTORY,
    SCREEN_GAMEOVER
} GameScreen;

typedef struct
{
    char name[32];
    int level;
    int xp;
    int maxXP;
    int souls;
    int selectedCoin;
} PlayerData;

void DrawDoomText(Font font, bool fontLoaded, const char *text, int x, int y, int fontSize, Color color)
{
    if (fontLoaded)
    {
        DrawTextEx(font, text, (Vector2){x, y}, fontSize, fontSize * 0.05f, color);
    }
    else
    {
        DrawText(text, x, y, fontSize, color);
    }
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "NoomEternal - Coin Strip Arena");
    SetTargetFPS(60);

    GameScreen currentScreen = SCREEN_HOME;

    PlayerData player = {
        .name = "SLAYER",
        .level = 1,
        .xp = 350,
        .maxXP = 1000,
        .souls = 666,
        .selectedCoin = 0};

    Texture2D background = {0};
    Texture2D btnShop = {0};
    Texture2D btnPlay = {0};
    Texture2D btnBack = {0};
    Texture2D btnBuy = {0};
    Texture2D btnSkin = {0};
    Texture2D btnCancel = {0};
    Texture2D btnContinue = {0};
    Texture2D btnRetry = {0};
    Texture2D btnMenu = {0};
    Texture2D btnRestart = {0};
    Texture2D coinTextures[6] = {0};

    bool backgroundLoaded = false;

    if (FileExists("assets/doom_eternal_tower.png"))
    {
        background = LoadTexture("assets/doom_eternal_tower.png");
        backgroundLoaded = true;
    }

    if (FileExists("assets/SHOP.png"))
        btnShop = LoadTexture("assets/SHOP.png");
    if (FileExists("assets/PLAY.png"))
        btnPlay = LoadTexture("assets/PLAY.png");
    if (FileExists("assets/BACK.png"))
        btnBack = LoadTexture("assets/BACK.png");
    if (FileExists("assets/BUY.png"))
        btnBuy = LoadTexture("assets/BUY.png");
    if (FileExists("assets/SKIN.png"))
        btnSkin = LoadTexture("assets/SKIN.png");
    if (FileExists("assets/CANCEL.png"))
        btnCancel = LoadTexture("assets/CANCEL.png");
    if (FileExists("assets/CONTINUE.png"))
        btnContinue = LoadTexture("assets/CONTINUE.png");
    if (FileExists("assets/RETRY.png"))
        btnRetry = LoadTexture("assets/RETRY.png");
    if (FileExists("assets/MENU.png"))
        btnMenu = LoadTexture("assets/MENU.png");
    if (FileExists("assets/RESTART.png"))
        btnRestart = LoadTexture("assets/RESTART.png");

    for (int i = 0; i < 6; i++)
    {
        char path[64];
        snprintf(path, sizeof(path), "assets/Coin%d.png", i + 1);
        if (FileExists(path))
        {
            coinTextures[i] = LoadTexture(path);
        }
    }

    Font doomFont = {0};
    bool fontLoaded = false;
    if (FileExists("assets/AmazDooMLeft.ttf"))
    {
        doomFont = LoadFontEx("assets/AmazDooMLeft.ttf", 128, 0, 0);
        fontLoaded = true;
        SetTextureFilter(doomFont.texture, TEXTURE_FILTER_BILINEAR);
    }

    GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
    GuiSetStyle(DEFAULT, TEXT_SPACING, 2);

    GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, 0x4A0000FF);
    GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, 0x8B0000FF);
    GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, 0xFF0000FF);
    GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, 0xFF4500FF);
    GuiSetStyle(BUTTON, TEXT_COLOR_FOCUSED, 0xFF6A00FF);
    GuiSetStyle(BUTTON, BORDER_WIDTH, 3);
    GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, 0xFF4500FF);
    GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, 0xFF0000FF);

    float loadingProgress = 0.0f;
    bool coinOwned[6] = {true, false, false, false, false, false};
    int coinPrices[6] = {0, 100, 150, 200, 250, 300};

    while (!WindowShouldClose())
    {
        BeginDrawing();

        if (backgroundLoaded)
        {
            float scaleX = (float)SCREEN_WIDTH / background.width;
            float scaleY = (float)SCREEN_HEIGHT / background.height;
            float scale = (scaleX > scaleY) ? scaleX : scaleY;

            int drawWidth = (int)(background.width * scale);
            int drawHeight = (int)(background.height * scale);
            int drawX = (SCREEN_WIDTH - drawWidth) / 2;
            int drawY = (SCREEN_HEIGHT - drawHeight) / 2;

            DrawTexturePro(background,
                           (Rectangle){0, 0, (float)background.width, (float)background.height},
                           (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
                           (Vector2){0, 0}, 0.0f, WHITE);

            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 150});
        }
        else
        {
            ClearBackground((Color){20, 20, 30, 255});
        }

        switch (currentScreen)
        {
        case SCREEN_HOME:
        {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 100});

            // ----- PLAYER CARD -----
            int cardW = 380;
            int cardH = 190;
            DrawRectangle(20, 20, cardW, cardH, (Color){0, 0, 0, 200});
            DrawRectangleLinesEx((Rectangle){20, 20, cardW, cardH}, 3, (Color){255, 69, 0, 255});

            DrawDoomText(doomFont, fontLoaded, player.name, 35, 35, 42, ORANGE);
            DrawDoomText(doomFont, fontLoaded, TextFormat("LEVEL %d", player.level), 35, 90, 28, WHITE);

            // XP BAR
            DrawRectangle(35, 135, 300, 28, (Color){40, 0, 0, 255});
            float xpPercent = (float)player.xp / player.maxXP;
            DrawRectangle(35, 135, (int)(300 * xpPercent), 28, ORANGE);
            DrawRectangleLinesEx((Rectangle){35, 135, 300, 28}, 2, ORANGE);

            DrawDoomText(doomFont, fontLoaded, TextFormat("%d / %d XP", player.xp, player.maxXP), 40, 138, 20, WHITE);
            DrawDoomText(doomFont, fontLoaded, TextFormat("SOULS: %d", player.souls), 35, 165, 30, GOLD);

            // ----- BIG BUTTONS -----
            Vector2 mp = GetMousePosition();

            Rectangle shopBtn = {SCREEN_WIDTH / 2 - 350, SCREEN_HEIGHT - 220, 300, 160};
            Rectangle playBtn = {SCREEN_WIDTH / 2 + 50, SCREEN_HEIGHT - 220, 300, 160};

            if (btnShop.id)
                DrawTexturePro(btnShop, (Rectangle){0, 0, btnShop.width, btnShop.height}, shopBtn, (Vector2){0, 0}, 0, WHITE);
            if (btnPlay.id)
                DrawTexturePro(btnPlay, (Rectangle){0, 0, btnPlay.width, btnPlay.height}, playBtn, (Vector2){0, 0}, 0, WHITE);

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, shopBtn))
                currentScreen = SCREEN_SHOP;
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, playBtn))
            {
                currentScreen = SCREEN_LOADING;
                loadingProgress = 0.0f;
            }
        }
        break;

case SCREEN_SHOP:
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 120});

    // ---- TITLE ----
    DrawDoomText(doomFont, fontLoaded, "DEMON COIN SKINS",
                 SCREEN_WIDTH/2 - 300, 40, 60, ORANGE);
    DrawDoomText(doomFont, fontLoaded, TextFormat("SOULS: %d", player.souls),
                 SCREEN_WIDTH - 260, 50, 36, GOLD);

    // ---- NEW CALIBRATION ----
    // Tes images font 500x500 → zone utile 300x300
    // On va afficher les coins en 300x300 EXACT
    int coinSize = 300;              // Taille réelle affichée
    int buttonWidth = 260;           // Bouton large et clair
    int buttonHeight = 100;

    // Grille centrée
    int spacingX = 380;              // Espace horizontal idéal (1600px)
    int spacingY = 290;              // Espace vertical équilibré

    int startX = SCREEN_WIDTH/2 - spacingX;   // 3 colonnes
    int startY = 150;                         // Départ visuel propre

    Vector2 mp = GetMousePosition();

    for (int i = 0; i < 6; i++)
    {
        int col = i % 3;
        int row = i / 3;

        int x = startX + col * spacingX;
        int y = startY + row * spacingY;

        // ---------- COIN DISPLAY (exact 300×300) ----------
        DrawTexturePro(
            coinTextures[i],
            (Rectangle){0, 0, coinTextures[i].width, coinTextures[i].height},
            (Rectangle){x - coinSize/2, y - coinSize/2, coinSize, coinSize},
            (Vector2){0,0},
            0,
            WHITE
        );

        // ---------- BUTTON ----------
        Rectangle btn = {
            x - buttonWidth/2,
            y + coinSize/2 + 20,
            buttonWidth,
            buttonHeight
        };

        if (coinOwned[i])
        {
            // EQUIPPED
            if (player.selectedCoin == i)
            {
                DrawDoomText(doomFont, fontLoaded, "EQUIPPED",
                             x - 80,
                             y + coinSize/2 + 140,
                             34, GREEN);
            }
            else
            {
                // EQUIP button
                if (btnSkin.id)
                    DrawTexturePro(
                        btnSkin,
                        (Rectangle){0,0,btnSkin.width,btnSkin.height},
                        btn,
                        (Vector2){0,0},
                        0,
                        WHITE
                    );

                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)
                    && CheckCollisionPointRec(mp, btn))
                {
                    player.selectedCoin = i;
                }
            }
        }
        else
        {
            // BUY button
            Color tint = player.souls >= coinPrices[i] ? WHITE : (Color){120,120,120,255};

            if (btnBuy.id)
                DrawTexturePro(
                    btnBuy,
                    (Rectangle){0,0,btnBuy.width,btnBuy.height},
                    btn,
                    (Vector2){0,0},
                    0,
                    tint
                );

            // PRICE centered under button
            DrawDoomText(doomFont, fontLoaded,
                         TextFormat("%d", coinPrices[i]),
                         x - 20,
                         y + coinSize/2 + 145,
                         36,
                         GOLD);

            if (player.souls >= coinPrices[i]
                && CheckCollisionPointRec(mp, btn)
                && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                player.souls -= coinPrices[i];
                coinOwned[i] = true;
                player.selectedCoin = i;
            }
        }
    }

    // ---- BACK BUTTON ----
    Rectangle backB = {30, SCREEN_HEIGHT - 140, 260, 110};
    if (btnBack.id)
        DrawTexturePro(
            btnBack,
            (Rectangle){0,0,btnBack.width,btnBack.height},
            backB,
            (Vector2){0,0},
            0,
            WHITE
        );

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
        CheckCollisionPointRec(mp, backB))
    {
        currentScreen = SCREEN_HOME;
    }
}
break;




        case SCREEN_LOADING:
        {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 180});

            int centerX = SCREEN_WIDTH / 2;
            int centerY = SCREEN_HEIGHT / 2 - 80;

            DrawCircle(centerX, centerY, 140, (Color){60, 30, 20, 220});
            DrawRing((Vector2){centerX, centerY}, 135, 145, 0, 360, 64, (Color){255, 140, 0, 255});

            for (int i = 0; i < 12; i++)
            {
                float angle = i * 30.0f + GetTime() * 50;
                float rad = angle * DEG2RAD;
                int rx = centerX + (int)(150 * cosf(rad));
                int ry = centerY + (int)(150 * sinf(rad));
                DrawCircle(rx, ry, 5, (Color){255, 69, 0, (unsigned char)(200 - i * 15)});
            }

            if (coinTextures[player.selectedCoin].id > 0)
            {
                int coinSize = 340; // occupe presque le cercle
                float scale = (float)coinSize / fmax(coinTextures[player.selectedCoin].width, coinTextures[player.selectedCoin].height);

                int dw = coinTextures[player.selectedCoin].width * scale;
                int dh = coinTextures[player.selectedCoin].height * scale;

                DrawTexturePro(
                    coinTextures[player.selectedCoin],
                    (Rectangle){0, 0, coinTextures[player.selectedCoin].width, coinTextures[player.selectedCoin].height},
                    (Rectangle){centerX - dw / 2, centerY - dh / 2, dw, dh},
                    (Vector2){0, 0}, 0, WHITE);
            }

            loadingProgress += 0.008f;
            if (loadingProgress > 1.0f)
                loadingProgress = 1.0f;

            int barWidth = 500;
            int barHeight = 35;
            int barX = (SCREEN_WIDTH - barWidth) / 2;
            int barY = SCREEN_HEIGHT / 2 + 120;

            DrawRectangle(barX, barY, barWidth, barHeight, (Color){40, 0, 0, 255});
            DrawRectangle(barX, barY, (int)(barWidth * loadingProgress), barHeight, (Color){255, 69, 0, 255});
            DrawRectangleLinesEx((Rectangle){barX, barY, barWidth, barHeight}, 3, (Color){255, 140, 0, 255});

            const char *loadText = "LOADING...";
            Vector2 loadMeasure = fontLoaded ? MeasureTextEx(doomFont, loadText, 32, 32 * 0.05f) : (Vector2){MeasureText(loadText, 32), 32};
            DrawDoomText(doomFont, fontLoaded, loadText, (SCREEN_WIDTH - loadMeasure.x) / 2, barY - 50, 32, (Color){255, 140, 0, 255});

            if (loadingProgress >= 1.0f)
            {
                currentScreen = SCREEN_GAME;
            }

            Vector2 mousePos = GetMousePosition();
            Rectangle cancelBtnRect = {30, SCREEN_HEIGHT - 140, 280, 110};
            if (btnCancel.id > 0)
            {
                DrawTexturePro(btnCancel,
                               (Rectangle){0, 0, (float)btnCancel.width, (float)btnCancel.height},
                               cancelBtnRect, (Vector2){0, 0}, 0.0f, WHITE);

                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, cancelBtnRect))
                {
                    currentScreen = SCREEN_HOME;
                }
            }
        }
        break;

        case SCREEN_GAME:
        {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 50});

            const char *title = "COIN STRIP ARENA";
            int titleSize = 48;
            Vector2 titleMeasure = fontLoaded ? MeasureTextEx(doomFont, title, titleSize, titleSize * 0.05f) : (Vector2){MeasureText(title, titleSize), titleSize};
            DrawDoomText(doomFont, fontLoaded, title, (SCREEN_WIDTH - titleMeasure.x) / 2, 25, titleSize, (Color){255, 69, 0, 255});

            int boardY = 200;
            int slotSize = 80;
            int slotSpacing = 10;
            int totalWidth = 12 * slotSize + 11 * slotSpacing;
            int startX = (SCREEN_WIDTH - totalWidth) / 2;

            for (int i = 0; i < 12; i++)
            {
                int x = startX + i * (slotSize + slotSpacing);
                DrawRectangle(x, boardY, slotSize, slotSize, (Color){20, 20, 30, 255});
                DrawRectangleLinesEx((Rectangle){x, boardY, slotSize, slotSize}, 2, (Color){100, 50, 50, 255});

                for (int r = 0; r < 3; r++)
                {
                    float rx = x + 20 + r * 20;
                    float ry = boardY + 40;
                    DrawCircle(rx, ry, 2, (Color){80, 30, 30, 100});
                }
            }

            int coinPositions[5] = {2, 4, 6, 8, 10};
            for (int i = 0; i < 5; i++)
            {
                int x = startX + coinPositions[i] * (slotSize + slotSpacing);
                DrawCircle(x + slotSize / 2, boardY + slotSize / 2, 30, (Color){255, 140, 0, 255});
                DrawRing((Vector2){x + slotSize / 2, boardY + slotSize / 2}, 28, 32, 0, 360, 32, (Color){255, 69, 0, 255});
            }

            DrawDoomText(doomFont, fontLoaded, "Click an empty space to move the coin on its right", 50, 350, 22, (Color){200, 200, 200, 255});
            DrawDoomText(doomFont, fontLoaded, "YOUR TURN", 50, 380, 32, (Color){255, 69, 0, 255});

            Vector2 mousePos = GetMousePosition();

            Rectangle restartBtnRect = {SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT - 150, 350, 130};
            if (btnRestart.id > 0)
            {
                DrawTexturePro(btnRestart,
                               (Rectangle){0, 0, (float)btnRestart.width, (float)btnRestart.height},
                               restartBtnRect, (Vector2){0, 0}, 0.0f, WHITE);
            }

            Rectangle menuBtnRect = {SCREEN_WIDTH - 380, SCREEN_HEIGHT - 150, 350, 130};
            if (btnMenu.id > 0)
            {
                DrawTexturePro(btnMenu,
                               (Rectangle){0, 0, (float)btnMenu.width, (float)btnMenu.height},
                               menuBtnRect, (Vector2){0, 0}, 0.0f, WHITE);

                if (CheckCollisionPointRec(mousePos, menuBtnRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    currentScreen = SCREEN_HOME;
                }
            }
        }
        break;

        case SCREEN_VICTORY:
        {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){255, 100, 0, 30});

            const char *title = "VICTORY";
            int titleSize = 100;
            Vector2 titleMeasure = fontLoaded ? MeasureTextEx(doomFont, title, titleSize, titleSize * 0.05f) : (Vector2){MeasureText(title, titleSize), titleSize};
            DrawDoomText(doomFont, fontLoaded, title, (SCREEN_WIDTH - titleMeasure.x) / 2, 80, titleSize, (Color){255, 200, 0, 255});

            int centerX = SCREEN_WIDTH / 2;
            int centerY = 300;
            DrawCircle(centerX, centerY, 80, (Color){255, 200, 0, 200});
            DrawRing((Vector2){centerX, centerY}, 75, 85, 0, 360, 64, (Color){255, 140, 0, 255});

            DrawDoomText(doomFont, fontLoaded, "SOULS EARNED: +150", centerX - 150, 420, 28, (Color){255, 215, 0, 255});
            DrawDoomText(doomFont, fontLoaded, "XP GAINED: +200", centerX - 120, 455, 28, (Color){255, 140, 0, 255});

            Vector2 mousePos = GetMousePosition();

            Rectangle continueBtnRect = {SCREEN_WIDTH - 310, SCREEN_HEIGHT - 140, 280, 110};
            if (btnContinue.id > 0)
            {
                DrawTexturePro(btnContinue,
                               (Rectangle){0, 0, (float)btnContinue.width, (float)btnContinue.height},
                               continueBtnRect, (Vector2){0, 0}, 0.0f, WHITE);

                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, continueBtnRect))
                {
                    currentScreen = SCREEN_HOME;
                }
            }

            Rectangle retryBtnRect = {30, SCREEN_HEIGHT - 140, 280, 110};
            if (btnRetry.id > 0)
            {
                DrawTexturePro(btnRetry,
                               (Rectangle){0, 0, (float)btnRetry.width, (float)btnRetry.height},
                               retryBtnRect, (Vector2){0, 0}, 0.0f, WHITE);

                if (CheckCollisionPointRec(mousePos, retryBtnRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    currentScreen = SCREEN_LOADING;
                    loadingProgress = 0.0f;
                }
            }
        }
        break;

        case SCREEN_GAMEOVER:
        {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){30, 0, 0, 100});

            const char *title = "GAME OVER";
            int titleSize = 90;
            Vector2 titleMeasure = fontLoaded ? MeasureTextEx(doomFont, title, titleSize, titleSize * 0.05f) : (Vector2){MeasureText(title, titleSize), titleSize};
            DrawDoomText(doomFont, fontLoaded, title, (SCREEN_WIDTH - titleMeasure.x) / 2, 100, titleSize, (Color){150, 0, 0, 255});

            int centerX = SCREEN_WIDTH / 2;
            int centerY = 320;
            DrawCircle(centerX, centerY, 70, (Color){80, 0, 0, 200});
            DrawRing((Vector2){centerX, centerY}, 65, 75, 0, 360, 64, (Color){150, 50, 50, 255});

            DrawDoomText(doomFont, fontLoaded, "TIME SURVIVED: 2:34", centerX - 150, 420, 26, (Color){200, 100, 100, 255});
            DrawDoomText(doomFont, fontLoaded, "FINAL SCORE: 850", centerX - 120, 455, 26, (Color){200, 100, 100, 255});

            Vector2 mousePos = GetMousePosition();

            Rectangle retryBtnRect = {SCREEN_WIDTH - 310, SCREEN_HEIGHT - 140, 280, 110};
            if (btnRetry.id > 0)
            {
                DrawTexturePro(btnRetry,
                               (Rectangle){0, 0, (float)btnRetry.width, (float)btnRetry.height},
                               retryBtnRect, (Vector2){0, 0}, 0.0f, WHITE);

                if (CheckCollisionPointRec(mousePos, retryBtnRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    currentScreen = SCREEN_LOADING;
                    loadingProgress = 0.0f;
                }
            }

            Rectangle menuBtnRect = {30, SCREEN_HEIGHT - 140, 280, 110};
            if (btnMenu.id > 0)
            {
                DrawTexturePro(btnMenu,
                               (Rectangle){0, 0, (float)btnMenu.width, (float)btnMenu.height},
                               menuBtnRect, (Vector2){0, 0}, 0.0f, WHITE);

                if (CheckCollisionPointRec(mousePos, menuBtnRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    currentScreen = SCREEN_HOME;
                }
            }
        }
        break;
        }

        EndDrawing();
    }

    if (backgroundLoaded)
    {
        UnloadTexture(background);
    }

    if (fontLoaded)
    {
        UnloadFont(doomFont);
    }

    if (btnShop.id > 0)
        UnloadTexture(btnShop);
    if (btnPlay.id > 0)
        UnloadTexture(btnPlay);
    if (btnBack.id > 0)
        UnloadTexture(btnBack);
    if (btnBuy.id > 0)
        UnloadTexture(btnBuy);
    if (btnSkin.id > 0)
        UnloadTexture(btnSkin);
    if (btnCancel.id > 0)
        UnloadTexture(btnCancel);
    if (btnContinue.id > 0)
        UnloadTexture(btnContinue);
    if (btnRetry.id > 0)
        UnloadTexture(btnRetry);
    if (btnMenu.id > 0)
        UnloadTexture(btnMenu);
    if (btnRestart.id > 0)
        UnloadTexture(btnRestart);

    for (int i = 0; i < 6; i++)
    {
        if (coinTextures[i].id > 0)
        {
            UnloadTexture(coinTextures[i]);
        }
    }

    CloseWindow();

    return 0;
}
