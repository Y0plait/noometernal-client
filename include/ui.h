#ifndef UI_H
#define UI_H

#include "types.h"

// Charger tous les assets (textures, fonts)
void LoadAssets(Assets* assets);

// Décharger tous les assets
void UnloadAssets(Assets* assets);

// Dessiner du texte avec la police DOOM
void DrawDoomText(Font font, bool fontLoaded, const char* text, int x, int y, int fontSize, Color color);

// Dessiner l'écran HOME
void DrawHomeScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, float* loadingProgress, float transitionAlpha);

// Dessiner l'écran SHOP
void DrawShopScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, bool coinOwned[6], int coinPrices[6], int* currentCoin);

// Dessiner l'écran LOADING
void DrawLoadingScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, float* loadingProgress);

// Dessiner l'écran GAME
void DrawGameScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, GameState* game);

// Dessiner l'écran VICTORY
void DrawVictoryScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, float* loadingProgress);

// Dessiner l'écran GAMEOVER
void DrawGameOverScreen(Assets* assets, PlayerData* player, GameScreen* currentScreen, float* loadingProgress);

#endif // UI_H
