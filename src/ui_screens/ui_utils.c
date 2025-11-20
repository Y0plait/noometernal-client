#include "ui/ui_utils.h"
#include <raylib.h>

// Fonction utilitaire pour créer une zone cliquable centrée réduite
// ratio: 0.0 à 1.0, où 0.5 = 50% de la taille originale
Rectangle GetCenteredHitbox(Rectangle btn, float ratio)
{
    float newWidth = btn.width * ratio;
    float newHeight = btn.height * ratio;
    float offsetX = (btn.width - newWidth) / 2.0f;
    float offsetY = (btn.height - newHeight) / 2.0f;
    
    return (Rectangle){
        btn.x + offsetX,
        btn.y + offsetY,
        newWidth,
        newHeight
    };
}

// Pas de réduction - utilise le bouton entier
Rectangle GetFullHitbox(Rectangle btn)
{
    return btn;
}

void DrawDoomText(Font font, bool fontLoaded, const char *text, int x, int y, int fontSize, Color color)
{
    if (fontLoaded)
    {
        DrawTextEx(font, text, (Vector2){x, y}, fontSize, fontSize * 0.05f, color);
    }
    else
    {
        DrawText(text, x, y, fontSize, color);
    }
}
