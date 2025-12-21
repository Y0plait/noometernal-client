#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include "types.h"

/**
 * @brief Renders the current game screen using the provided assets and state
 * information.
 *
 * @param assets        Shared asset collection used for rendering sprites,
 * fonts, and other media.
 * @param player        Player-specific data needed for HUD elements and status
 * indicators.
 * @param currentScreen Struct describing the currently active screen and any
 * overlay state.
 * @param game          Core game state that drives the world rendering logic.
 * @param settings      Game-wide settings such as graphical options and
 * accessibility toggles.
 */
void DrawGameScreen(Assets* assets, PlayerData* player,
					GameScreen* currentScreen, GameState* game,
					GameSettings* settings);

#endif // GAME_SCREEN_H
