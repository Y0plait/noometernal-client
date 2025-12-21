#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include "raylib.h"
#include "types.h"

/**
 * @brief Updates the background music based on the current screen and settings.
 * Handles fading between tracks and volume control.
 *
 * @param assets Pointer to the loaded assets (containing music streams).
 * @param settings Pointer to the game settings (volume, enabled state).
 * @param currentScreen The current active screen.
 * @param audioAvailable Boolean indicating if audio device is ready.
 */
void UpdateBackgroundMusic(Assets* assets, GameSettings* settings,
						   GameScreen currentScreen, bool audioAvailable);

#endif // AUDIO_MANAGER_H
