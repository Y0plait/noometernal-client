#ifndef SHOP_SCREEN_H
#define SHOP_SCREEN_H

#include "types.h"
#include <stdbool.h>

/**
 * @brief Renders the shop interface, allowing the player to view and purchase coins.
 *
 * @param assets Pointer to the loaded game assets (textures, fonts, etc.) required for rendering.
 * @param player Pointer to the current player data, including coins and inventory.
 * @param currentScreen Pointer to the active game screen to manage navigation or transitions.
 * @param coinOwned Array of booleans indicating whether each coin has already been purchased.
 * @param coinPrices Array of integers representing the current price of each coin available in the shop.
 * @param currentCoin Pointer to the index of the coin currently highlighted or selected in the shop UI.
 * @param settings Pointer to the game settings that may affect shop behavior (e.g., UI scale, currency settings).
 */
void DrawShopScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, bool coinOwned[6], int coinPrices[6], int *currentCoin, GameSettings *settings);

#endif // SHOP_SCREEN_H
