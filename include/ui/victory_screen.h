#ifndef VICTORY_SCREEN_H
#define VICTORY_SCREEN_H

#include "types.h"

/**
 * @brief Renders the victory screen.
 *
 * This function draws the victory screen using the provided assets, player
 * data, and current game state. It also updates the loading progress indicator
 * as needed.
 *
 * @param assets Pointer to the assets context used for rendering textures,
 * fonts, etc.
 * @param player Pointer to the player data that influences the victory display.
 * @param currentScreen Pointer to the currently active game screen for state
 * tracking.
 * @param loadingProgress Pointer to the loading progress value to be updated
 * while rendering.
 * @param settings Pointer to the game settings that may affect visual or layout
 * details.
 */
void DrawVictoryScreen(Assets* assets, PlayerData* player,
					   GameScreen* currentScreen, float* loadingProgress,
					   GameSettings* settings);

#endif // VICTORY_SCREEN_H
