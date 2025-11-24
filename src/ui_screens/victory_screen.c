/**
 * @brief Renders the victory screen UI with background, graphics, and interactive buttons.
 *
 * This function handles drawing the victory screen including the scaled background, overlay,
 * victory title text, selected coin display, rewards text, and continue/retry buttons.
 * Button states change when hovered and actions trigger screen transitions and loading resets.
 *
 * @param assets Pointer to the Assets structure containing textures and fonts used for rendering.
 * @param player Pointer to the PlayerData structure holding the currently selected coin information.
 * @param currentScreen Pointer to the current GameScreen, used for context if needed (unused here).
 * @param loadingProgress Pointer to the loading progress float that is reset when retrying.
 * @param settings Pointer to the GameSettings structure updated to initiate screen transitions.
 */
#include "ui/victory_screen.h"
#include "ui/ui_utils.h"
#include <raylib.h>

/* ============================================================
   ======================== VICTORY SCREEN =====================
   ============================================================ */

void DrawVictoryScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, float *loadingProgress, GameSettings *settings)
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
        DrawRectangle(0, 0, 1600, 800, (Color){255, 100, 0, 30});
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "VICTORY",
                 (1600 - 400) / 2, 80, 100, GOLD);

    int centerX = 1600 / 2;
    int centerY = 300;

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
                 "SOULS EARNED: +150",
                 centerX - 150, 420, 28, GOLD);

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "XP GAINED: +200",
                 centerX - 120, 455, 28, ORANGE);

    Vector2 mousePos = GetMousePosition();

    int btnWidth = 500;
    int btnHeight = 350;
    int padding = 40;

    Rectangle continueBtnRect = {1600 - btnWidth - padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle continueHitbox = GetCenteredHitbox(continueBtnRect, 0.4f);

    if (assets->btnContinue.id > 0)
    {
        Color continueTint = CheckCollisionPointRec(mousePos, continueHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnContinue,
            (Rectangle){0, 0, assets->btnContinue.width, assets->btnContinue.height},
            continueBtnRect,
            (Vector2){0, 0},
            0.0f,
            continueTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, continueHitbox))
        {
            settings->targetScreen = SCREEN_HOME;
            settings->isTransitioning = true;
        }
    }

    Rectangle retryBtnRect = {padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle retryHitbox = GetCenteredHitbox(retryBtnRect, 0.4f);

    if (assets->btnRetry.id > 0)
    {
        Color retryTint = CheckCollisionPointRec(mousePos, retryHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnRetry,
            (Rectangle){0, 0, assets->btnRetry.width, assets->btnRetry.height},
            retryBtnRect,
            (Vector2){0, 0},
            0.0f,
            retryTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, retryHitbox))
        {
            settings->targetScreen = SCREEN_LOADING;
            settings->isTransitioning = true;
            *loadingProgress = 0.0f;
        }
    }
}
