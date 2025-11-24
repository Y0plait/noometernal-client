#ifndef UI_H
#define UI_H

#include "types.h"

// Asset management
void LoadAssets(Assets* assets);
/**
 * @brief Releases all resources held by the given assets container.
 *
 * @param assets Pointer to the assets structure whose resources are to be unloaded.
 */
void UnloadAssets(Assets* assets);

// Include all screen headers
#include "ui/ui_utils.h"
#include "ui/home_screen.h"
#include "ui/shop_screen.h"
#include "ui/loading_screen.h"
#include "ui/game_screen.h"
#include "ui/victory_screen.h"
#include "ui/gameover_screen.h"

#endif // UI_H

