#ifndef SETTINGS_UI_H
#define SETTINGS_UI_H

#include "raylib.h"
#include "types.h"

/**
 * @brief Draws the settings button in the top-right corner and handles
 * interactions.
 *
 * @param assets Pointer to the loaded assets.
 * @param transitionAlpha Current screen transition alpha value (for fading).
 * @param showSettings Pointer to the boolean controlling the visibility of the
 * settings panel.
 */
void DrawSettingsButton(Assets* assets, float transitionAlpha,
						bool* showSettings);

/**
 * @brief Draws the settings panel and handles user interactions with sliders
 * and toggles.
 *
 * @param assets Pointer to the loaded assets.
 * @param settings Pointer to the game settings structure to update.
 * @param audioAvailable Boolean indicating if audio device is ready.
 * @param showSettings Pointer to the visibility flag so the panel can close
 * itself.
 */
void DrawSettingsPanel(Assets* assets, GameSettings* settings,
					   bool audioAvailable, bool* showSettings);

#endif // SETTINGS_UI_H
