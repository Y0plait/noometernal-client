#include "raylib.h"
#include "types.h"
#include "ui.h"
#include "game_logic.h"

#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 800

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
    
    Assets assets = {0};
    LoadAssets(&assets);
    
    float loadingProgress = 0.0f;
    bool coinOwned[6] = {true, false, false, false, false, false};
    int coinPrices[6] = {0, 100, 150, 200, 250, 300};
    
    GameState game;
    InitGameBoard(&game);
    
    while (!WindowShouldClose())
    {
        BeginDrawing();
        
            // Draw background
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

            // Draw current screen
            switch (currentScreen)
            {
                case SCREEN_HOME:
                    DrawHomeScreen(&assets, &player, &currentScreen, &loadingProgress);
                    break;
                
                case SCREEN_SHOP:
                    DrawShopScreen(&assets, &player, &currentScreen, coinOwned, coinPrices);
                    break;
                
                case SCREEN_LOADING:
                    DrawLoadingScreen(&assets, &player, &currentScreen, &loadingProgress);
                    break;
                
                case SCREEN_GAME:
                    DrawGameScreen(&assets, &player, &currentScreen, &game);
                    
                    // L'IA joue son tour si c'est à elle
                    if (!game.gameOver && game.currentPlayer == -1) {
                        // Petit délai pour voir l'IA "réfléchir"
                        static float aiThinkTime = 0;
                        aiThinkTime += GetFrameTime();
                        if (aiThinkTime > 0.5f) {
                            AIPlayTurn(&game);
                            CheckGameOver(&game);
                            aiThinkTime = 0;
                        }
                    }
                    
                    // Vérifier la victoire
                    if (game.gameOver && game.winner == 1) {
                        player.souls += 150;
                        player.xp += 200;
                        currentScreen = SCREEN_VICTORY;
                    } else if (game.gameOver && game.winner == -1) {
                        currentScreen = SCREEN_GAMEOVER;
                    }
                    break;
                
                case SCREEN_VICTORY:
                    DrawVictoryScreen(&assets, &currentScreen, &loadingProgress);
                    break;
                
                case SCREEN_GAMEOVER:
                    DrawGameOverScreen(&assets, &currentScreen, &loadingProgress);
                    break;
            }

        EndDrawing();
    }

    UnloadAssets(&assets);
    CloseWindow();

    return 0;
}
