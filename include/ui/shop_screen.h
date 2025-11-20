#ifndef SHOP_SCREEN_H
#define SHOP_SCREEN_H

#include "types.h"
#include <stdbool.h>

void DrawShopScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, bool coinOwned[6], int coinPrices[6], int *currentCoin, GameSettings *settings);

#endif // SHOP_SCREEN_H
