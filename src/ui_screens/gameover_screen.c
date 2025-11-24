/**
 * @brief Renders the Game Over screen, including the background, selected coin display, statistics, and interactive buttons.
 *
 * This function draws a tinted background—either the scaled game background or a placeholder color—and overlays the
 * prominent "GAME OVER" title. It displays the currently selected coin at the center, followed by static placeholders
 * for survival time and final score. Two large buttons ("Retry" and "Menu") with hover highlighting and click handling
 * are rendered at the bottom corners. Button interactions update the provided @p settings to trigger screen transitions
 * and reset the loading progress when retrying.
 *
 * @param assets Pointer to the loaded asset set containing textures and fonts used for rendering.
 * @param player Pointer to the player data structure, used here to determine which coin texture to display.
 * @param currentScreen Unused in the current implementation but maintained for interface consistency with other screens.
 * @param loadingProgress Pointer to the loading progress meter, reset when the retry button is clicked.
 * @param settings Pointer to the shared game settings used to initiate screen transitions.
 */
#include "ui/gameover_screen.h"
#include "ui/ui_utils.h"
#include <raylib.h>

/* ============================================================
   ======================== GAME OVER SCREEN ===================
   ============================================================ */

void DrawGameOverScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, float *loadingProgress, GameSettings *settings)
{
    // Background b2.jpg avec scaling comme game screen
    if (assets->gameBackground.id > 0)
    {
        float scaleX = (float)1600 / assets->gameBackground.width;
        float scaleY = (float)800 / assets->gameBackground.height;
        float scale = (scaleX > scaleY) ? scaleX : scaleY;
        
        int drawWidth = (int)(assets->gameBackground.width * scale);
        int drawHeight = (int)(assets->gameBackground.height * scale);
        int drawX = (1600 - drawWidth) / 2;
        int drawY = (800 - drawHeight) / 2;
        
        DrawTexturePro(
            assets->gameBackground,
            (Rectangle){0, 0, (float)assets->gameBackground.width, (float)assets->gameBackground.height},
            (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
            (Vector2){0, 0},
            0.0f,
            WHITE);
        
        DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 150});
    }
    else
    {
        DrawRectangle(0, 0, 1600, 800, (Color){30, 0, 0, 100});
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "GAME OVER",
                 (1600 - 450) / 2, 100, 90, (Color){150, 0, 0, 255});

    int centerX = 1600 / 2;
    int centerY = 320;

    // Afficher le coin sélectionné au centre
    int coinDisplaySize = 350;
    if (assets->coinTextures[player->selectedCoin].id > 0)
    {
        DrawTexturePro(
            assets->coinTextures[player->selectedCoin],
            (Rectangle){0, 0, assets->coinTextures[player->selectedCoin].width, assets->coinTextures[player->selectedCoin].height},
            (Rectangle){centerX - coinDisplaySize / 2, centerY - coinDisplaySize / 2, coinDisplaySize, coinDisplaySize},
            (Vector2){0, 0},
            0.0f,
            WHITE);
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "TIME SURVIVED: 2:34",
                 centerX - 150, 420, 26, (Color){200, 100, 100, 255});

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "FINAL SCORE: 850",
                 centerX - 120, 455, 26, (Color){200, 100, 100, 255});

    Vector2 mousePos = GetMousePosition();

    int btnWidth = 500;
    int btnHeight = 350;
    int padding = 40;

    Rectangle retryBtnRect = {1600 - btnWidth - padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle retryHitbox2 = GetCenteredHitbox(retryBtnRect, 0.4f);

    if (assets->btnRetry.id > 0)
    {
        Color retryTint = CheckCollisionPointRec(mousePos, retryHitbox2) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnRetry,
            (Rectangle){0, 0, assets->btnRetry.width, assets->btnRetry.height},
            retryBtnRect,
            (Vector2){0, 0},
            0.0f,
            retryTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, retryHitbox2))
        {
            settings->targetScreen = SCREEN_LOADING;
            settings->isTransitioning = true;
            *loadingProgress = 0.0f;
        }
    }

    Rectangle menuBtnRect = {padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle menuHitbox2 = GetCenteredHitbox(menuBtnRect, 0.4f);

    if (assets->btnMenu.id > 0)
    {
        Color menuTint = CheckCollisionPointRec(mousePos, menuHitbox2) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnMenu,
            (Rectangle){0, 0, assets->btnMenu.width, assets->btnMenu.height},
            menuBtnRect,
            (Vector2){0, 0},
            0.0f,
            menuTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, menuHitbox2))
        {
            settings->targetScreen = SCREEN_HOME;
            settings->isTransitioning = true;
        }
    }
}
