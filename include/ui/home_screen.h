#ifndef HOME_SCREEN_H
#define HOME_SCREEN_H

#include "types.h"

/**
 * @brief Renders the home screen UI using the provided assets and player state.
 *
 * Draws the home screen interface based on the current game settings, player
 * data, and transition state. The loading progress and transition alpha control
 * visual feedback during asynchronous asset loading or screen transitions.
 *
 * @param assets         Pointer to the shared assets required for rendering.
 * @param player         Pointer to the player data used to personalize the UI.
 * @param currentScreen  Pointer to the current game screen state for
 * context-sensitive updates.
 * @param loadingProgress Pointer to the loading progress value to display
 * progress UI.
 * @param transitionAlpha Alpha value to apply for transition effects between
 * screens.
 * @param settings       Pointer to the game settings that affect home screen
 * presentation.
 */
void DrawHomeScreen(Assets* assets, PlayerData* player,
					GameScreen* currentScreen, float* loadingProgress,
					float transitionAlpha, GameSettings* settings);

#endif // HOME_SCREEN_H
