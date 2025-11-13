#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include <stdio.h>
#include <string.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

typedef enum {
    SCREEN_HOME,
    SCREEN_SHOP,
    SCREEN_LOADING,
    SCREEN_GAME,
    SCREEN_VICTORY,
    SCREEN_GAMEOVER
} GameScreen;

typedef struct {
    char name[32];
    int level;
    int xp;
    int maxXP;
    int souls;
    int selectedCoin;
} PlayerData;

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
        .selectedCoin = 0
    };
    
    Texture2D background = {0};
    bool backgroundLoaded = false;
    
    if (FileExists("../assets/doom_eternal_tower.png")) {
        background = LoadTexture("../assets/doom_eternal_tower.png");
        backgroundLoaded = true;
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
        
            if (backgroundLoaded) {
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
            } else {
                ClearBackground((Color){20, 20, 30, 255});
            }

            switch (currentScreen)
            {
                case SCREEN_HOME:
                {
                    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 100});
                    
                    DrawRectangle(20, 20, 280, 140, (Color){0, 0, 0, 200});
                    DrawRectangleLinesEx((Rectangle){20, 20, 280, 140}, 3, (Color){255, 69, 0, 255});
                    
                    DrawText(player.name, 35, 30, 24, (Color){255, 140, 0, 255});
                    DrawText(TextFormat("LEVEL %d", player.level), 35, 60, 18, (Color){200, 200, 200, 255});
                    
                    DrawRectangle(35, 90, 250, 20, (Color){40, 0, 0, 255});
                    float xpPercent = (float)player.xp / player.maxXP;
                    DrawRectangle(35, 90, (int)(250 * xpPercent), 20, (Color){255, 69, 0, 255});
                    DrawRectangleLinesEx((Rectangle){35, 90, 250, 20}, 2, (Color){255, 140, 0, 255});
                    DrawText(TextFormat("%d / %d XP", player.xp, player.maxXP), 40, 92, 16, WHITE);
                    
                    DrawText(TextFormat("SOULS: %d", player.souls), 35, 125, 18, (Color){255, 215, 0, 255});
                    
                    DrawRectangle(20, SCREEN_HEIGHT - 120, 150, 100, (Color){0, 0, 0, 200});
                    DrawRectangleLinesEx((Rectangle){20, SCREEN_HEIGHT - 120, 150, 100}, 3, (Color){255, 69, 0, 255});
                    GuiSetStyle(BUTTON, TEXT_SIZE, 22);
                    if (GuiButton((Rectangle){30, SCREEN_HEIGHT - 110, 130, 80}, "#142# SHOP"))
                    {
                        currentScreen = SCREEN_SHOP;
                    }
                    
                    DrawRectangle(SCREEN_WIDTH - 270, SCREEN_HEIGHT - 180, 250, 160, (Color){0, 0, 0, 200});
                    DrawRectangleLinesEx((Rectangle){SCREEN_WIDTH - 270, SCREEN_HEIGHT - 180, 250, 160}, 4, (Color){255, 0, 0, 255});
                    DrawCircle(SCREEN_WIDTH - 145, SCREEN_HEIGHT - 110, 30, (Color){255, 0, 0, 200});
                    DrawRing((Vector2){SCREEN_WIDTH - 145, SCREEN_HEIGHT - 110}, 28, 32, 0, 360, 32, (Color){255, 69, 0, 255});
                    
                    GuiSetStyle(BUTTON, TEXT_SIZE, 32);
                    if (GuiButton((Rectangle){SCREEN_WIDTH - 260, SCREEN_HEIGHT - 170, 230, 140}, "#132# PLAY"))
                    {
                        currentScreen = SCREEN_LOADING;
                        loadingProgress = 0.0f;
                    }
                    GuiSetStyle(BUTTON, TEXT_SIZE, 20);
                    
                } break;
                
                case SCREEN_SHOP:
                {
                    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 120});
                    
                    const char* title = "DEMON COIN SKINS";
                    int titleSize = 50;
                    int titleWidth = MeasureText(title, titleSize);
                    DrawText(title, (SCREEN_WIDTH - titleWidth) / 2, 40, titleSize, (Color){255, 69, 0, 255});
                    
                    int startX = 150;
                    int startY = 150;
                    int spacing = 350;
                    int rowSpacing = 300;
                    
                    for (int i = 0; i < 6; i++) {
                        int col = i % 3;
                        int row = i / 3;
                        int x = startX + col * spacing;
                        int y = startY + row * rowSpacing;
                        
                        DrawCircle(x, y, 65, (Color){40, 20, 10, 200});
                        DrawRing((Vector2){x, y}, 60, 68, 0, 360, 32, (Color){255, 140, 0, 255});
                        
                        for (int j = 0; j < 8; j++) {
                            float angle = j * 45.0f;
                            float rad = angle * DEG2RAD;
                            int rx = x + (int)(70 * cosf(rad));
                            int ry = y + (int)(70 * sinf(rad));
                            DrawCircle(rx, ry, 3, (Color){255, 69, 0, 150});
                        }
                        
                        DrawText(TextFormat("COIN %d", i + 1), x - 35, y - 10, 20, (Color){255, 200, 100, 255});
                        
                        Rectangle btnRect = {x - 80, y + 80, 160, 40};
                        DrawRectangleRec(btnRect, (Color){139, 0, 0, 200});
                        DrawRectangleLinesEx(btnRect, 2, (Color){255, 69, 0, 255});
                        
                        const char* btnText;
                        Color textColor;
                        if (coinOwned[i]) {
                            btnText = player.selectedCoin == i ? "EQUIPPED" : "SELECT";
                            textColor = player.selectedCoin == i ? (Color){0, 255, 100, 255} : (Color){255, 200, 100, 255};
                        } else {
                            btnText = TextFormat("%d SOULS", coinPrices[i]);
                            textColor = player.souls >= coinPrices[i] ? (Color){255, 215, 0, 255} : (Color){150, 150, 150, 255};
                        }
                        
                        int textW = MeasureText(btnText, 18);
                        DrawText(btnText, x - textW/2, y + 90, 18, textColor);
                        
                        Vector2 mousePos = GetMousePosition();
                        if (CheckCollisionPointRec(mousePos, btnRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                            if (coinOwned[i]) {
                                player.selectedCoin = i;
                            } else if (player.souls >= coinPrices[i]) {
                                player.souls -= coinPrices[i];
                                coinOwned[i] = true;
                                player.selectedCoin = i;
                            }
                        }
                    }
                    
                    if (GuiButton((Rectangle){30, SCREEN_HEIGHT - 70, 150, 50}, "#121# BACK"))
                    {
                        currentScreen = SCREEN_HOME;
                    }
                    
                } break;
                
                case SCREEN_LOADING:
                {
                    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 180});
                    
                    int centerX = SCREEN_WIDTH / 2;
                    int centerY = SCREEN_HEIGHT / 2 - 80;
                    
                    DrawCircle(centerX, centerY, 120, (Color){60, 30, 20, 220});
                    DrawRing((Vector2){centerX, centerY}, 115, 125, 0, 360, 64, (Color){255, 140, 0, 255});
                    
                    for (int i = 0; i < 12; i++) {
                        float angle = i * 30.0f + GetTime() * 50;
                        float rad = angle * DEG2RAD;
                        int rx = centerX + (int)(130 * cosf(rad));
                        int ry = centerY + (int)(130 * sinf(rad));
                        DrawCircle(rx, ry, 4, (Color){255, 69, 0, (unsigned char)(200 - i * 15)});
                    }
                    
                    DrawText(TextFormat("COIN %d", player.selectedCoin + 1), centerX - 40, centerY - 10, 24, (Color){255, 200, 100, 255});
                    
                    loadingProgress += 0.008f;
                    if (loadingProgress > 1.0f) loadingProgress = 1.0f;
                    
                    int barWidth = 500;
                    int barHeight = 30;
                    int barX = (SCREEN_WIDTH - barWidth) / 2;
                    int barY = SCREEN_HEIGHT / 2 + 120;
                    
                    DrawRectangle(barX, barY, barWidth, barHeight, (Color){40, 0, 0, 255});
                    DrawRectangle(barX, barY, (int)(barWidth * loadingProgress), barHeight, (Color){255, 69, 0, 255});
                    DrawRectangleLinesEx((Rectangle){barX, barY, barWidth, barHeight}, 3, (Color){255, 140, 0, 255});
                    
                    const char* loadText = "LOADING...";
                    int loadW = MeasureText(loadText, 24);
                    DrawText(loadText, (SCREEN_WIDTH - loadW) / 2, barY - 40, 24, (Color){255, 140, 0, 255});
                    
                    if (loadingProgress >= 1.0f) {
                        currentScreen = SCREEN_GAME;
                    }
                    
                    if (GuiButton((Rectangle){30, SCREEN_HEIGHT - 70, 150, 50}, "CANCEL"))
                    {
                        currentScreen = SCREEN_HOME;
                    }
                    
                } break;
                
                case SCREEN_GAME:
                {
                    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 50});
                    
                    const char* title = "COIN STRIP ARENA";
                    int titleSize = 40;
                    int titleWidth = MeasureText(title, titleSize);
                    DrawText(title, (SCREEN_WIDTH - titleWidth) / 2, 30, titleSize, (Color){255, 69, 0, 255});
                    
                    int boardY = 200;
                    int slotSize = 80;
                    int slotSpacing = 10;
                    int totalWidth = 12 * slotSize + 11 * slotSpacing;
                    int startX = (SCREEN_WIDTH - totalWidth) / 2;
                    
                    for (int i = 0; i < 12; i++) {
                        int x = startX + i * (slotSize + slotSpacing);
                        DrawRectangle(x, boardY, slotSize, slotSize, (Color){20, 20, 30, 255});
                        DrawRectangleLinesEx((Rectangle){x, boardY, slotSize, slotSize}, 2, (Color){100, 50, 50, 255});
                        
                        for (int r = 0; r < 3; r++) {
                            float rx = x + 20 + r * 20;
                            float ry = boardY + 40;
                            DrawCircle(rx, ry, 2, (Color){80, 30, 30, 100});
                        }
                    }
                    
                    int coinPositions[5] = {2, 4, 6, 8, 10};
                    for (int i = 0; i < 5; i++) {
                        int x = startX + coinPositions[i] * (slotSize + slotSpacing);
                        DrawCircle(x + slotSize/2, boardY + slotSize/2, 30, (Color){255, 140, 0, 255});
                        DrawRing((Vector2){x + slotSize/2, boardY + slotSize/2}, 28, 32, 0, 360, 32, (Color){255, 69, 0, 255});
                    }
                    
                    DrawText("Click an empty space to move the coin on its right", 50, 350, 18, (Color){200, 200, 200, 255});
                    DrawText("YOUR TURN", 50, 380, 24, (Color){255, 69, 0, 255});
                    
                    GuiSetStyle(BUTTON, TEXT_SIZE, 18);
                    if (GuiButton((Rectangle){50, SCREEN_HEIGHT - 80, 120, 50}, "UNDO")) {}
                    if (GuiButton((Rectangle){SCREEN_WIDTH/2 - 60, SCREEN_HEIGHT - 80, 120, 50}, "RESTART")) {}
                    if (GuiButton((Rectangle){SCREEN_WIDTH - 170, SCREEN_HEIGHT - 80, 120, 50}, "QUIT")) {
                        currentScreen = SCREEN_HOME;
                    }
                    GuiSetStyle(BUTTON, TEXT_SIZE, 20);
                    
                } break;
                
                case SCREEN_VICTORY:
                {
                    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){255, 100, 0, 30});
                    
                    const char* title = "VICTORY";
                    int titleSize = 100;
                    int titleWidth = MeasureText(title, titleSize);
                    DrawText(title, (SCREEN_WIDTH - titleWidth) / 2, 80, titleSize, (Color){255, 200, 0, 255});
                    
                    int centerX = SCREEN_WIDTH / 2;
                    int centerY = 300;
                    DrawCircle(centerX, centerY, 80, (Color){255, 200, 0, 200});
                    DrawRing((Vector2){centerX, centerY}, 75, 85, 0, 360, 64, (Color){255, 140, 0, 255});
                    
                    DrawText("SOULS EARNED: +150", centerX - 120, 420, 22, (Color){255, 215, 0, 255});
                    DrawText("XP GAINED: +200", centerX - 100, 450, 22, (Color){255, 140, 0, 255});
                    
                    if (GuiButton((Rectangle){SCREEN_WIDTH - 220, SCREEN_HEIGHT - 80, 180, 50}, "#132# CONTINUE")) {
                        currentScreen = SCREEN_HOME;
                    }
                    if (GuiButton((Rectangle){40, SCREEN_HEIGHT - 80, 150, 50}, "RETRY")) {
                        currentScreen = SCREEN_LOADING;
                        loadingProgress = 0.0f;
                    }
                    
                } break;
                
                case SCREEN_GAMEOVER:
                {
                    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){30, 0, 0, 100});
                    
                    const char* title = "GAME OVER";
                    int titleSize = 90;
                    int titleWidth = MeasureText(title, titleSize);
                    DrawText(title, (SCREEN_WIDTH - titleWidth) / 2, 100, titleSize, (Color){150, 0, 0, 255});
                    
                    int centerX = SCREEN_WIDTH / 2;
                    int centerY = 320;
                    DrawCircle(centerX, centerY, 70, (Color){80, 0, 0, 200});
                    DrawRing((Vector2){centerX, centerY}, 65, 75, 0, 360, 64, (Color){150, 50, 50, 255});
                    
                    DrawText("TIME SURVIVED: 2:34", centerX - 120, 420, 20, (Color){200, 100, 100, 255});
                    DrawText("FINAL SCORE: 850", centerX - 100, 450, 20, (Color){200, 100, 100, 255});
                    
                    if (GuiButton((Rectangle){SCREEN_WIDTH - 200, SCREEN_HEIGHT - 80, 160, 50}, "RETRY")) {
                        currentScreen = SCREEN_LOADING;
                        loadingProgress = 0.0f;
                    }
                    if (GuiButton((Rectangle){40, SCREEN_HEIGHT - 80, 180, 50}, "#121# MAIN MENU")) {
                        currentScreen = SCREEN_HOME;
                    }
                    
                } break;
            }

        EndDrawing();
    }

    if (backgroundLoaded) {
        UnloadTexture(background);
    }
    
    CloseWindow();

    return 0;
}
