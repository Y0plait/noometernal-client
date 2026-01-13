/**
 * @file ui_utils.c
 * @brief Implementation of UI utility functions.
 *
 * Provides helper functions for hitbox calculations and custom font text
 * rendering.
 */

/**
 * @brief Creates a hitbox centered inside the provided button rectangle, scaled
 * by a given ratio.
 *
 * @param btn The original button rectangle to derive the new hitbox from.
 * @param ratio The scale factor for the hitbox (0.0 to 1.0, where 0.5 produces
 * a half-size hitbox).
 * @return Rectangle A new Rectangle centered within the original and scaled by
 * the ratio.
 */

/**
 * @brief Returns the provided button rectangle as-is to allow full-area
 * interaction.
 *
 * @param btn The rectangle representing the button area.
 * @return Rectangle The same rectangle supplied as input.
 */

/**
 * @brief Draws text using the supplied font if loaded; otherwise falls back to
 * default drawing.
 *
 * @param font The font to draw the text with.
 * @param fontLoaded Indicates whether the custom font has been loaded
 * successfully.
 * @param text The null-terminated string to be drawn.
 * @param x The x-coordinate of the text's starting position.
 * @param y The y-coordinate of the text's baseline.
 * @param fontSize The desired font size for drawing.
 * @param color The color to render the text in.
 */
#include "ui/ui_utils.h"
#include <raylib.h>

// Utility helper that builds a centered hitbox scaled down from the original
// button ratio: 0.0 to 1.0, where 0.5 equals half of the original size
Rectangle GetCenteredHitbox(Rectangle btn, float ratio) {
	float newWidth = btn.width * ratio;
	float newHeight = btn.height * ratio;
	float offsetX = (btn.width - newWidth) / 2.0f;
	float offsetY = (btn.height - newHeight) / 2.0f;

	return (Rectangle){btn.x + offsetX, btn.y + offsetY, newWidth, newHeight};
}

// No reduction applied; use the full button bounds
Rectangle GetFullHitbox(Rectangle btn) { return btn; }

void DrawDoomText(Font font, bool fontLoaded, const char* text, int x, int y,
				  int fontSize, Color color) {
	if (fontLoaded) {
		DrawTextEx(font, text, (Vector2){x, y}, fontSize, fontSize * 0.05f,
				   color);
	} else {
		DrawText(text, x, y, fontSize, color);
	}
}
