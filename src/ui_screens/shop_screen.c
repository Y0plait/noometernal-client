#include "ui/shop_screen.h"
#include "ui/ui_utils.h"
#include <raylib.h>

/* ============================================================
   ========================= SHOP SCREEN =======================
   ============================================================ */

void DrawShopScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen,
                    bool coinOwned[6], int coinPrices[6], int *currentCoin, GameSettings *settings)
{
    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 140});

    // BACK BUTTON en haut à gauche
    Vector2 mp = GetMousePosition();
    Rectangle backB = {30, 30, 280, 300};
    Rectangle backHitbox = GetCenteredHitbox(backB, 0.4f);
    Color backTint = CheckCollisionPointRec(mp, backHitbox) ? (Color){255, 200, 100, 255} : WHITE;
    DrawTexturePro(
        assets->btnBack,
        (Rectangle){0, 0, assets->btnBack.width, assets->btnBack.height},
        backB, (Vector2){0, 0}, 0, backTint);

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
        CheckCollisionPointRec(mp, backHitbox))
    {
        settings->targetScreen = SCREEN_HOME;
        settings->isTransitioning = true;
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 TextFormat("SOULS: %d", player->souls), 1600 - 260, 50, 36, GOLD);
    
    int centerX = 1600 / 2;
    int centerY = 400;
    
    // Indicateurs de position (points rouges)
    int dotSpacing = 30;
    int dotY = 150;
    int dotsStartX = centerX - (6 * dotSpacing) / 2;
    for (int i = 0; i < 6; i++)
    {
        Color dotColor = (i == *currentCoin) ? (Color){255, 50, 0, 255} : (Color){100, 30, 20, 255};
        int dotSize = (i == *currentCoin) ? 12 : 8;
        DrawCircle(dotsStartX + i * dotSpacing, dotY, dotSize, dotColor);
    }
    
    // Grande pièce au centre (500x500)
    int coinSize = 500;
    Rectangle coinRect = {
        centerX - coinSize / 2,
        centerY - coinSize / 2 - 50,
        coinSize,
        coinSize
    };
    
    if (assets->coinTextures[*currentCoin].id > 0)
    {
        DrawTexturePro(
            assets->coinTextures[*currentCoin],
            (Rectangle){0, 0, assets->coinTextures[*currentCoin].width, assets->coinTextures[*currentCoin].height},
            coinRect,
            (Vector2){0, 0},
            0,
            WHITE);
    }
    
    // Boutons et prix
    int btnWidth = 400;
    int btnHeight = 300;
    int btnY = 800 - btnHeight;
    
    // Flèches de navigation gauche/droite en bas à côté du bouton principal
// === FLÈCHES DE NAVIGATION AUTOUR DE LA PIÈCE ==================
int arrowSize   = 60;
int arrowMargin = 40;

// Centre de la pièce
float coinCenterX = coinRect.x + coinRect.width  / 2.0f;
float coinCenterY = coinRect.y + coinRect.height / 2.0f;

// ---- FLÈCHE GAUCHE (coin précédent) ----
Rectangle leftArrow = {
    coinRect.x - arrowMargin - arrowSize,      // à gauche de la pièce
    coinCenterY - arrowSize / 2.0f,
    arrowSize,
    arrowSize
};

Color leftColor = CheckCollisionPointRec(mp, leftArrow)
                    ? (Color){255, 80, 40, 255}
                    : (Color){200, 50, 30, 255};

// Triangle pointant vers la gauche
DrawTriangle(
    (Vector2){leftArrow.x + leftArrow.width, leftArrow.y},                     // haut droite
    (Vector2){leftArrow.x + leftArrow.width, leftArrow.y + leftArrow.height},  // bas droite
    (Vector2){leftArrow.x, leftArrow.y + leftArrow.height/2.0f},               // milieu gauche
    leftColor
);

if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, leftArrow))
{
    if (*currentCoin > 0)
        (*currentCoin)--;
    else
        *currentCoin = 5;   // boucle sur le dernier
}

// ---- FLÈCHE DROITE (coin suivant) ----
Rectangle rightArrow = {
    coinRect.x + coinRect.width + arrowMargin,  // à droite de la pièce
    coinCenterY - arrowSize / 2.0f,
    arrowSize,
    arrowSize
};

Color rightColor = CheckCollisionPointRec(mp, rightArrow)
                    ? (Color){255, 80, 40, 255}
                    : (Color){200, 50, 30, 255};

// Triangle pointant vers la droite
DrawTriangle(
    (Vector2){rightArrow.x, rightArrow.y},                          // haut gauche
    (Vector2){rightArrow.x, rightArrow.y + rightArrow.height},      // bas gauche
    (Vector2){rightArrow.x + rightArrow.width, rightArrow.y + rightArrow.height/2.0f},
    rightColor
);

if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, rightArrow))
{
    if (*currentCoin < 5)
        (*currentCoin)++;
    else
        *currentCoin = 0;   // boucle sur le premier
}

    
    if (coinOwned[*currentCoin])
    {
        if (player->selectedCoin == *currentCoin)
        {
            // Bouton EQUIPPED
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "EQUIPPED",
                         centerX - 120, btnY + 70,
                         48, GREEN);
        }
        else
        {
            // Bouton EQUIP
            Rectangle equipBtn = {centerX - btnWidth / 2, btnY, btnWidth, btnHeight};
            Rectangle equipHitbox = GetCenteredHitbox(equipBtn, 0.4f);
            Color equipTint = CheckCollisionPointRec(mp, equipHitbox) ? (Color){255, 200, 100, 255} : WHITE;
            
            if (assets->btnSkin.id > 0)
            {
                DrawTexturePro(
                    assets->btnSkin,
                    (Rectangle){0, 0, assets->btnSkin.width, assets->btnSkin.height},
                    equipBtn,
                    (Vector2){0, 0},
                    0,
                    equipTint);
            }
            else
            {
                DrawRectangle(equipBtn.x, equipBtn.y, equipBtn.width, equipBtn.height, (Color){0, 100, 0, 200});
                DrawDoomText(assets->doomFont, assets->fontLoaded,
                             "EQUIP",
                             centerX - 80, btnY + 70,
                             48, WHITE);
            }
            
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, equipHitbox))
            {
                player->selectedCoin = *currentCoin;
            }
        }
    }
    else
    {
        // Afficher le prix au-dessus du bouton BUY
        DrawDoomText(assets->doomFont, assets->fontLoaded,
                     TextFormat("%d SOULS", coinPrices[*currentCoin]),
                     centerX - 100, btnY + 20 ,
                     38, GOLD);
        
        // Bouton BUY
        Rectangle buyBtn = {centerX - btnWidth / 2, btnY, btnWidth, btnHeight};
        Rectangle buyHitbox = GetCenteredHitbox(buyBtn, 0.4f);
        bool canAfford = player->souls >= coinPrices[*currentCoin];
        Color buyTint = (Color){120, 120, 120, 255};
        
        if (canAfford)
        {
            buyTint = CheckCollisionPointRec(mp, buyHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        }
        
        if (assets->btnBuy.id > 0)
        {
            DrawTexturePro(
                assets->btnBuy,
                (Rectangle){0, 0, assets->btnBuy.width, assets->btnBuy.height},
                buyBtn,
                (Vector2){0, 0},
                0,
                buyTint);
        }
        else
        {
            DrawRectangle(buyBtn.x, buyBtn.y, buyBtn.width, buyBtn.height, canAfford ? (Color){200, 100, 0, 200} : (Color){60, 60, 60, 200});
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "BUY",
                         centerX - 50, btnY + 70,
                         48, canAfford ? WHITE : (Color){100, 100, 100, 255});
        }
        
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, buyHitbox) && canAfford)
        {
            player->souls -= coinPrices[*currentCoin];
            coinOwned[*currentCoin] = true;
            player->selectedCoin = *currentCoin;
        }
    }

    
}
