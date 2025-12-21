#ifndef UI_UTILS_H
#define UI_UTILS_H

#include "raylib.h"
#include "types.h"

// Fonction utilitaire pour créer une zone cliquable centrée réduite
Rectangle GetCenteredHitbox(Rectangle btn, float ratio);

// Pas de réduction - utilise le bouton entier
Rectangle GetFullHitbox(Rectangle btn);

// Dessiner du texte avec la police DOOM
/**
 * @brief Renders Doom-style text using the specified font and styling
 * parameters.
 *
 * @param font The font to use for rendering.
 * @param fontLoaded Indicates whether the font was successfully loaded.
 * @param text Null-terminated string containing the text to draw.
 * @param x X-coordinate of the upper-left corner of the text.
 * @param y Y-coordinate of the upper-left corner of the text.
 * @param fontSize Size of the font in pixels.
 * @param color Color used to render the text.
 */
void DrawDoomText(Font font, bool fontLoaded, const char* text, int x, int y,
				  int fontSize, Color color);

#endif // UI_UTILS_H
