#ifndef GAMEOVER_SCREEN_H
#define GAMEOVER_SCREEN_H

#include "types.h"

/**
 * Renders the game over screen using the provided assets, player data, and
 * current screen context.
 *
 * @param assets Pointer to the loaded assets required for rendering UI
 * elements.
 * @param player Pointer to the current player data, including stats to display.
 * @param currentScreen Pointer to the current game screen data to allow
 * transitions or context-sensitive behavior.
 * @param loadingProgress Pointer to an optional loading progress value used to
 * display ongoing asset loading states.
 * @param settings Pointer to the game settings governing display preferences
 * and behavior.
 */
void DrawGameOverScreen(Assets* assets, PlayerData* player,
						GameScreen* currentScreen, float* loadingProgress,
						GameSettings* settings);

#endif // GAMEOVER_SCREEN_H
