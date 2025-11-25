/**
 * @brief Renders the loading screen with a rotating coin, progress tracking, particle decorations, and a cancel button.
 *
 * This function displays an overlay covering the entire viewport, draws the selected coin texture centered on the screen with a smooth rotation,
 * increments and clamps the loading progress, renders decorative particle circles beneath the coin, and updates transition targets when loading completes.
 * It also draws a cancel button that transitions back to the home screen when clicked.
 *
 * @param assets Pointer to the loaded asset bundle containing textures, fonts, and button graphics.
 * @param player Pointer to the player data, including the selected coin index for display.
 * @param currentScreen Pointer to the current GameScreen (unused in this implementation but kept for API consistency).
 * @param loadingProgress Pointer to the current loading progress ratio [0.0, 1.0]; this function increments it over time.
 * @param settings Pointer to the runtime settings structure used to trigger screen transitions.
 */
#include "ui/loading_screen.h"
#include "ui/ui_utils.h"
#include <raylib.h>
#include <math.h>
#include <stdio.h>

/* ============================================================
   ======================== LOADING SCREEN =====================
   ============================================================ */

void DrawLoadingScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, float *loadingProgress, GameSettings *settings)
{

    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 180});

    int centerX = 1600 / 2;
    int centerY = 800 / 2 - 60;


    // --- COIN DISPLAY WITH ROTATION (SANS BOUGER) ---
    if (assets->coinTextures[player->selectedCoin].id > 0)
    {
        int coinDisplaySize = 645;
        float scale = (float)coinDisplaySize /
                      fmaxf(assets->coinTextures[player->selectedCoin].width,
                            assets->coinTextures[player->selectedCoin].height);

        int drawWidth  = (int)(assets->coinTextures[player->selectedCoin].width * scale);
        int drawHeight = (int)(assets->coinTextures[player->selectedCoin].height * scale);

        float rotation = GetTime() * 75.0f;   // rotation douce

        // Rectangles
        Rectangle src = (Rectangle){
            0, 0,
            assets->coinTextures[player->selectedCoin].width,
            assets->coinTextures[player->selectedCoin].height
        };

        // IMPORTANT : dest.x et dest.y = POSITION DU CENTRE
        Rectangle dest = (Rectangle){
            centerX,
            centerY,
            drawWidth,
            drawHeight
        };

        // Pivot au centre exact → garantit AUCUN déplacement
        Vector2 origin = (Vector2){ drawWidth / 2, drawHeight / 2 };

        DrawTexturePro(
            assets->coinTextures[player->selectedCoin],
            src,
            dest,
            origin,
            rotation,
            WHITE
        );
    }

    // --- LOADING PROGRESS (visual only) ---
    *loadingProgress += 0.35f * GetFrameTime();
    if (*loadingProgress > 1.0f)
        *loadingProgress -= 1.0f;

    int barY = centerY + 220;
    DrawDoomText(
        assets->doomFont,
        assets->fontLoaded,
        "",
        (1600 - 200) / 2,
        barY - 50,
        32,
        ORANGE
    );

    // Petit effet de particules (décoration) sous le coin
    for (int i = 0; i < 3; i++)
    {
        int px = centerX - 30 + i * 30;
        int py = centerY + 280 + (int)(sinf(GetTime() * 2 + i) * 5);
        DrawCircle(px, py, 6, (Color){255, 69, 0, (unsigned char)(200 - i * 40)});
    }

    if (settings->onlineMatchReady)
    {
        settings->onlineMatchReady = false;
        settings->onlineMatchActive = true;
        settings->targetScreen = SCREEN_GAME;
        settings->isTransitioning = true;
    }

    const char *statusText = settings->onlineError[0] ? settings->onlineError : settings->onlineStatus;
    if (statusText[0] != '\0')
    {
        DrawDoomText(assets->doomFont, assets->fontLoaded,
                     statusText,
                     (1600 / 2) - 350,
                     centerY + 300,
                     28,
                     settings->onlineError[0] ? RED : ORANGE);
    }

    // --- CANCEL BUTTON ---
    Vector2 mousePos = GetMousePosition();
    Rectangle cancelBtnRect = (Rectangle){40, 800 - 245 - 40, 350, 245};
    Rectangle cancelHitbox = GetCenteredHitbox(cancelBtnRect, 0.4f);

    if (assets->btnCancel.id > 0)
    {
        Color cancelTint = CheckCollisionPointRec(mousePos, cancelHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnCancel,
            (Rectangle){0, 0, assets->btnCancel.width, assets->btnCancel.height},
            cancelBtnRect,
            (Vector2){0, 0},
            0.0f,
            cancelTint
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, cancelHitbox))
        {
            settings->onlineMatchCancelRequested = true;
            settings->onlineStatus[0] = '\0';
            snprintf(settings->onlineError, sizeof(settings->onlineError),
                     "Connexion annulée par l'utilisateur");
            settings->targetScreen = SCREEN_HOME;
            settings->isTransitioning = true;
        }
    }
}
