#ifndef UI_UTILS_H
#define UI_UTILS_H

#include "raylib.h"
#include "types.h"

// Fonction utilitaire pour créer une zone cliquable centrée réduite
Rectangle GetCenteredHitbox(Rectangle btn, float ratio);

// Pas de réduction - utilise le bouton entier
Rectangle GetFullHitbox(Rectangle btn);

// Dessiner du texte avec la police DOOM
void DrawDoomText(Font font, bool fontLoaded, const char* text, int x, int y, int fontSize, Color color);

#endif // UI_UTILS_H
