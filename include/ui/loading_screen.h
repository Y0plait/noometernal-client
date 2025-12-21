#ifndef LOADING_SCREEN_H
#define LOADING_SCREEN_H

#include "types.h"

/**
 * Renders the loading screen, updating visuals according to the current assets,
 * player data, screen state, loading progress, and game settings.
 *
 * @param assets Pointer to the shared assets required for rendering.
 * @param player Pointer to the player data used for contextual information.
 * @param currentScreen Pointer to the current game screen state.
 * @param loadingProgress Pointer to the float representing overall loading
 * progress.
 * @param settings Pointer to the active game settings affecting the loading
 * screen.
 */
void DrawLoadingScreen(Assets* assets, PlayerData* player,
					   GameScreen* currentScreen, float* loadingProgress,
					   GameSettings* settings);

#endif // LOADING_SCREEN_H
