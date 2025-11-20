#include "ui.h"
#include "game_logic.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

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

void LoadAssets(Assets *assets)
{
    assets->backgroundLoaded = false;
    assets->fontLoaded = false;
    assets->musicLoaded = false;
    assets->introLoaded = false;

    if (FileExists("assets/doom_eternal_tower.png"))
    {
        assets->background = LoadTexture("assets/doom_eternal_tower.png");
        assets->backgroundLoaded = true;
    }
    
    if (FileExists("assets/b2.jpg"))
    {
        assets->gameBackground = LoadTexture("assets/b2.jpg");
    }

    if (FileExists("assets/lobby.mp3"))
    {
        assets->lobbyMusic = LoadMusicStream("assets/lobby.mp3");
        assets->musicLoaded = true;
    }
    
    if (FileExists("assets/song.mp3"))
    {
        assets->songMusic = LoadMusicStream("assets/song.mp3");
    }
    
    // Configurer les buffers vidéo pour une meilleure fluidité
    SetMediaFlag(MEDIA_VIDEO_QUEUE, 512);        // Augmenter la capacité de la queue vidéo
    SetMediaFlag(MEDIA_AUDIO_QUEUE, 256);        // Augmenter la capacité de la queue audio
    SetMediaFlag(MEDIA_VIDEO_MAX_DELAY, 100);    // Réduire le délai max vidéo
    SetMediaFlag(MEDIA_AUDIO_DECODED_BUFFER, 192000); // Buffer audio plus large
    
    // Charger la vidéo d'intro
    if (FileExists("assets/Intro.mp4"))
    {
        assets->introVideo = LoadMedia("assets/Intro.mp4");
        if (assets->introVideo.ctx != NULL)
        {
            assets->introLoaded = true;
        }
    }

    if (FileExists("assets/SHOP.png"))
        assets->btnShop = LoadTexture("assets/SHOP.png");
    if (FileExists("assets/PLAY.png"))
        assets->btnPlay = LoadTexture("assets/PLAY.png");
    if (FileExists("assets/BACK.png"))
        assets->btnBack = LoadTexture("assets/BACK.png");
    if (FileExists("assets/BUY.png"))
        assets->btnBuy = LoadTexture("assets/BUY.png");
    if (FileExists("assets/SKIN.png"))
        assets->btnSkin = LoadTexture("assets/SKIN.png");
    if (FileExists("assets/CANCEL.png"))
        assets->btnCancel = LoadTexture("assets/CANCEL.png");
    if (FileExists("assets/CONTINUE.png"))
        assets->btnContinue = LoadTexture("assets/CONTINUE.png");
    if (FileExists("assets/RETRY.png"))
        assets->btnRetry = LoadTexture("assets/RETRY.png");
    if (FileExists("assets/MENU.png"))
        assets->btnMenu = LoadTexture("assets/MENU.png");
    if (FileExists("assets/RESTART.png"))
        assets->btnRestart = LoadTexture("assets/RESTART.png");
    if (FileExists("assets/settings.png"))
        assets->btnSettings = LoadTexture("assets/settings.png");
    if (FileExists("assets/carres.png"))
        assets->slotTexture = LoadTexture("assets/carres.png");

    for (int i = 0; i < 6; i++)
    {
        char path[64];
        snprintf(path, sizeof(path), "assets/Coin%d.png", i + 1);
        if (FileExists(path))
            assets->coinTextures[i] = LoadTexture(path);
    }

    if (FileExists("assets/AmazDooMLeft.ttf"))
    {
        assets->doomFont = LoadFontEx("assets/AmazDooMLeft.ttf", 128, 0, 0);
        assets->fontLoaded = true;
        SetTextureFilter(assets->doomFont.texture, TEXTURE_FILTER_BILINEAR);
    }

    assets->eternalFontLoaded = false;
    if (FileExists("assets/EternalUiRegular-BWZGd.ttf"))
    {
        assets->eternalFont = LoadFontEx("assets/EternalUiRegular-BWZGd.ttf", 64, 0, 0);
        assets->eternalFontLoaded = true;
        SetTextureFilter(assets->eternalFont.texture, TEXTURE_FILTER_BILINEAR);
    }
}

void UnloadAssets(Assets *assets)
{
    if (assets->backgroundLoaded)
        UnloadTexture(assets->background);
    if (assets->gameBackground.id > 0)
        UnloadTexture(assets->gameBackground);
    if (assets->fontLoaded)
        UnloadFont(assets->doomFont);
    if (assets->eternalFontLoaded)
        UnloadFont(assets->eternalFont);
    if (assets->musicLoaded)
    {
        UnloadMusicStream(assets->lobbyMusic);
        UnloadMusicStream(assets->songMusic);
    }
    
    // Décharger la vidéo d'intro
    if (assets->introLoaded)
    {
        UnloadMedia(&assets->introVideo);
    }

    if (assets->btnShop.id > 0)
        UnloadTexture(assets->btnShop);
    if (assets->btnPlay.id > 0)
        UnloadTexture(assets->btnPlay);
    if (assets->btnBack.id > 0)
        UnloadTexture(assets->btnBack);
    if (assets->btnBuy.id > 0)
        UnloadTexture(assets->btnBuy);
    if (assets->btnSkin.id > 0)
        UnloadTexture(assets->btnSkin);
    if (assets->btnCancel.id > 0)
        UnloadTexture(assets->btnCancel);
    if (assets->btnContinue.id > 0)
        UnloadTexture(assets->btnContinue);
    if (assets->btnRetry.id > 0)
        UnloadTexture(assets->btnRetry);
    if (assets->btnMenu.id > 0)
        UnloadTexture(assets->btnMenu);
    if (assets->btnRestart.id > 0)
        UnloadTexture(assets->btnRestart);
    if (assets->btnSettings.id > 0)
        UnloadTexture(assets->btnSettings);
    if (assets->slotTexture.id > 0)
        UnloadTexture(assets->slotTexture);

    for (int i = 0; i < 6; i++)
        if (assets->coinTextures[i].id > 0)
            UnloadTexture(assets->coinTextures[i]);
}
/* ============================================================
   ====================== HOME SCREEN FIX ======================
   ============================================================ */

void DrawHomeScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, float *loadingProgress, float transitionAlpha, GameSettings *settings)
{

    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, (unsigned char)(100 * transitionAlpha)});

    // === PLAYER STATS CARD (thème DOOM) ===
    int cardW = 420;
    int cardH = 240;
    int cardX = 30;
    int cardY = 30;

    DrawRectangle(cardX, cardY, cardW, cardH, (Color){15, 5, 5, (unsigned char)(230 * transitionAlpha)});
    DrawRectangleGradientV(cardX, cardY, cardW, cardH,
                           (Color){40, 10, 0, (unsigned char)(180 * transitionAlpha)}, 
                           (Color){10, 5, 5, (unsigned char)(230 * transitionAlpha)});

    DrawRectangleLinesEx((Rectangle){cardX, cardY, cardW, cardH}, 4, 
                        (Color){255, 69, 0, (unsigned char)(255 * transitionAlpha)});
    DrawRectangleLinesEx((Rectangle){cardX + 4, cardY + 4, cardW - 8, cardH - 8}, 2, 
                        (Color){180, 40, 0, (unsigned char)(200 * transitionAlpha)});

    DrawDoomText(assets->doomFont, assets->fontLoaded, player->name,
                 cardX + 18, cardY + 18, 48, (Color){60, 0, 0, (unsigned char)(255 * transitionAlpha)});
    DrawDoomText(assets->doomFont, assets->fontLoaded, player->name,
                 cardX + 15, cardY + 15, 48, (Color){255, 69, 0, (unsigned char)(255 * transitionAlpha)});

    // Username et Server IP (sous le nom)
    if (assets->eternalFontLoaded)
    {
        DrawTextEx(assets->eternalFont, TextFormat("%s @ %s", player->username, player->serverIP),
                   (Vector2){cardX + 15, cardY + 50}, 18, 0.9f, 
                   (Color){180, 180, 180, (unsigned char)(255 * transitionAlpha)});
    }
    else
    {
        DrawDoomText(assets->doomFont, assets->fontLoaded,
                     TextFormat("%s @ %s", player->username, player->serverIP),
                     cardX + 15, cardY + 50, 18, 
                     (Color){180, 180, 180, (unsigned char)(255 * transitionAlpha)});
    }

    // Niveau
    if (assets->eternalFontLoaded)
    {
        DrawTextEx(assets->eternalFont, "LVL", (Vector2){cardX + 15, cardY + 75},
                   24, 1.2f, (Color){150, 150, 150, (unsigned char)(255 * transitionAlpha)});
        DrawTextEx(assets->eternalFont, TextFormat("%d", player->level),
                   (Vector2){cardX + 75, cardY + 70}, 32, 1.6f, (Color){255, 200, 0, (unsigned char)(255 * transitionAlpha)});
    }
    else
    {
        DrawDoomText(assets->doomFont, assets->fontLoaded, "LVL",
                     cardX + 15, cardY + 75, 24, (Color){150, 150, 150, (unsigned char)(255 * transitionAlpha)});
        DrawDoomText(assets->doomFont, assets->fontLoaded,
                     TextFormat("%d", player->level),
                     cardX + 75, cardY + 70, 32, (Color){255, 200, 0, (unsigned char)(255 * transitionAlpha)});
    }

    // XP Bar
    int xpBarX = cardX + 15;
    int xpBarY = cardY + 120;
    int xpBarW = cardW - 30;
    int xpBarH = 35;

    DrawRectangle(xpBarX + 2, xpBarY + 2, xpBarW, xpBarH,
                  (Color){0, 0, 0, (unsigned char)(100 * transitionAlpha)});
    DrawRectangle(xpBarX, xpBarY, xpBarW, xpBarH, (Color){60, 10, 0, (unsigned char)(255 * transitionAlpha)});

    float xpPercent = (float)player->xp / player->maxXP;
    int xpFillWidth = (int)(xpBarW * xpPercent);

    DrawRectangleGradientH(
        xpBarX, xpBarY, xpFillWidth, xpBarH,
        (Color){255, 140, 0, (unsigned char)(255 * transitionAlpha)},
        (Color){255, 69, 0, (unsigned char)(255 * transitionAlpha)});

    DrawRectangleLinesEx((Rectangle){xpBarX, xpBarY, xpBarW, xpBarH}, 3, 
                        (Color){255, 69, 0, (unsigned char)(255 * transitionAlpha)});
    DrawRectangleLinesEx((Rectangle){xpBarX + 2, xpBarY + 2, xpBarW - 4, xpBarH - 4},
                         1, (Color){100, 30, 0, (unsigned char)(200 * transitionAlpha)});

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 TextFormat("%d / %d XP", player->xp, player->maxXP),
                 xpBarX + xpBarW / 2 - 70, xpBarY + 7, 22, 
                 (Color){255, 255, 255, (unsigned char)(255 * transitionAlpha)});

    DrawRectangle(cardX + 15, cardY + 170, cardW - 30, 2, 
                 (Color){255, 69, 0, (unsigned char)(150 * transitionAlpha)});

    // SOULS
    if (assets->eternalFontLoaded)
    {
        DrawTextEx(assets->eternalFont, "SOULS", (Vector2){cardX + 15, cardY + 185},
                   26, 1.3f, (Color){150, 120, 0, (unsigned char)(255 * transitionAlpha)});
        DrawTextEx(assets->eternalFont, TextFormat("%d", player->souls),
                   (Vector2){cardX + 140, cardY + 180},
                   36, 1.8f, (Color){255, 215, 0, (unsigned char)(255 * transitionAlpha)});
    }
    else
    {
        DrawDoomText(assets->doomFont, assets->fontLoaded, "SOULS",
                     cardX + 15, cardY + 185, 26, (Color){150, 120, 0, (unsigned char)(255 * transitionAlpha)});
        DrawDoomText(assets->doomFont, assets->fontLoaded,
                     TextFormat("%d", player->souls),
                     cardX + 140, cardY + 180, 36, (Color){255, 215, 0, (unsigned char)(255 * transitionAlpha)});
    }

    for (int i = 0; i < 3; i++)
    {
        int px = cardX + cardW - 30 - i * 15;
        int py = cardY + 195 + (int)(sinf(GetTime() * 2 + i) * 5);
        DrawCircle(px, py, 3, (Color){255, 215, 0, (unsigned char)((150 - i * 30) * transitionAlpha)});
    }

    Vector2 mp = GetMousePosition();

    // === SELECTED COIN DISPLAY ===
    int centerX = 1600 / 2;
    int centerY = 800 / 2;
    int coinDisplaySize = 500;

    if (assets->coinTextures[player->selectedCoin].id > 0)
    {
        Rectangle src = {0, 0,
            assets->coinTextures[player->selectedCoin].width,
            assets->coinTextures[player->selectedCoin].height};

        Rectangle dest = {
            centerX - coinDisplaySize / 2,
            centerY - coinDisplaySize / 2,
            coinDisplaySize,
            coinDisplaySize};

        DrawTexturePro(
            assets->coinTextures[player->selectedCoin],
            src, dest, (Vector2){0, 0}, 0, 
            (Color){255, 255, 255, (unsigned char)(255 * transitionAlpha)});
    }

    /* === Uniform Buttons === */

    int btnWidth = 500;
    int btnHeight = 350;
    int padding = 40;

    // SHOP bottom-left
    Rectangle shopBtn = {
        padding,
        800 - btnHeight - padding,
        btnWidth,
        btnHeight};

    // PLAY bottom-right
    Rectangle playBtn = {
        1600 - btnWidth - padding,
        800 - btnHeight - padding,
        btnWidth,
        btnHeight};

    // Hitboxes centrées réduites (40% de la taille)
    Rectangle shopHitbox = GetCenteredHitbox(shopBtn, 0.4f);
    Rectangle playHitbox = GetCenteredHitbox(playBtn, 0.4f);

    // DRAW SHOP
    if (assets->btnShop.id)
    {
        Color shopTint = CheckCollisionPointRec(mp, shopHitbox) ? 
            (Color){255, 200, 100, (unsigned char)(255 * transitionAlpha)} : 
            (Color){255, 255, 255, (unsigned char)(255 * transitionAlpha)};
        DrawTexturePro(
            assets->btnShop,
            (Rectangle){0, 0, assets->btnShop.width, assets->btnShop.height},
            shopBtn,
            (Vector2){0, 0},
            0,
            shopTint);
    }
    else
    {
        DrawRectangleLinesEx(shopBtn, 3, (Color){255, 203, 0, (unsigned char)(255 * transitionAlpha)});
        DrawDoomText(assets->doomFont, assets->fontLoaded, "SHOP",
                     shopBtn.x + btnWidth / 2 - 60,
                     shopBtn.y + btnHeight / 2 - 25,
                     50, (Color){255, 203, 0, (unsigned char)(255 * transitionAlpha)});
    }

    // DRAW PLAY
    if (assets->btnPlay.id)
    {
        Color playTint = CheckCollisionPointRec(mp, playHitbox) ? 
            (Color){255, 200, 100, (unsigned char)(255 * transitionAlpha)} : 
            (Color){255, 255, 255, (unsigned char)(255 * transitionAlpha)};
        DrawTexturePro(
            assets->btnPlay,
            (Rectangle){0, 0, assets->btnPlay.width, assets->btnPlay.height},
            playBtn,
            (Vector2){0, 0},
            0,
            playTint);
    }
    else
    {
        DrawRectangleLinesEx(playBtn, 4, (Color){255, 165, 0, (unsigned char)(255 * transitionAlpha)});
        DrawDoomText(assets->doomFont, assets->fontLoaded, "PLAY",
                     playBtn.x + btnWidth / 2 - 70,
                     playBtn.y + btnHeight / 2 - 30,
                     60, (Color){255, 165, 0, (unsigned char)(255 * transitionAlpha)});
    }

    // INTERACTIONS avec hitboxes réduites
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, playHitbox))
    {
        settings->targetScreen = SCREEN_LOADING;
        settings->isTransitioning = true;
        *loadingProgress = 0.0f;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mp, shopHitbox))
    {
        settings->targetScreen = SCREEN_SHOP;
        settings->isTransitioning = true;
    }
}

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

/* ============================================================
   ======================== LOADING SCREEN =====================
   ============================================================ */

void DrawLoadingScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, float *loadingProgress, GameSettings *settings)
{

    DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 180});

    int centerX = 1600 / 2;
    int centerY = 800 / 2 - 60;


    // --- COIN DISPLAY WITH ROTATION (SANS BOUGER) ---
    if (assets->coinTextures[player->selectedCoin].id > 0)
    {
        int coinDisplaySize = 645;
        float scale = (float)coinDisplaySize /
                      fmaxf(assets->coinTextures[player->selectedCoin].width,
                            assets->coinTextures[player->selectedCoin].height);

        int drawWidth  = (int)(assets->coinTextures[player->selectedCoin].width * scale);
        int drawHeight = (int)(assets->coinTextures[player->selectedCoin].height * scale);

        float rotation = GetTime() * 75.0f;   // rotation douce

        // Rectangles
        Rectangle src = (Rectangle){
            0, 0,
            assets->coinTextures[player->selectedCoin].width,
            assets->coinTextures[player->selectedCoin].height
        };

        // IMPORTANT : dest.x et dest.y = POSITION DU CENTRE
        Rectangle dest = (Rectangle){
            centerX,
            centerY,
            drawWidth,
            drawHeight
        };

        // Pivot au centre exact → garantit AUCUN déplacement
        Vector2 origin = (Vector2){ drawWidth / 2, drawHeight / 2 };

        DrawTexturePro(
            assets->coinTextures[player->selectedCoin],
            src,
            dest,
            origin,
            rotation,
            WHITE
        );
    }

    // --- LOADING PROGRESS ---
    *loadingProgress += 0.008f;
    if (*loadingProgress > 1.0f)
        *loadingProgress = 1.0f;

    int barY = centerY + 220;
    DrawDoomText(
        assets->doomFont,
        assets->fontLoaded,
        "",
        (1600 - 200) / 2,
        barY - 50,
        32,
        ORANGE
    );

    // Petit effet de particules (décoration) sous le coin
    for (int i = 0; i < 3; i++)
    {
        int px = centerX - 30 + i * 30;
        int py = centerY + 280 + (int)(sinf(GetTime() * 2 + i) * 5);
        DrawCircle(px, py, 6, (Color){255, 69, 0, (unsigned char)(200 - i * 40)});
    }

    if (*loadingProgress >= 1.0f)
    {
        settings->targetScreen = SCREEN_GAME;
        settings->isTransitioning = true;
    }

    // --- CANCEL BUTTON ---
    Vector2 mousePos = GetMousePosition();
    Rectangle cancelBtnRect = (Rectangle){40, 800 - 245 - 40, 350, 245};
    Rectangle cancelHitbox = GetCenteredHitbox(cancelBtnRect, 0.4f);

    if (assets->btnCancel.id > 0)
    {
        Color cancelTint = CheckCollisionPointRec(mousePos, cancelHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnCancel,
            (Rectangle){0, 0, assets->btnCancel.width, assets->btnCancel.height},
            cancelBtnRect,
            (Vector2){0, 0},
            0.0f,
            cancelTint
        );

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, cancelHitbox))
        {
            settings->targetScreen = SCREEN_HOME;
            settings->isTransitioning = true;
        }
    }
}

/* ============================================================
   ========================= GAME SCREEN =======================
   ============================================================ */

void DrawGameScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, GameState *game, GameSettings *settings)
{
    // Vérification de sécurité
    if (!game) return;

    // Background b2.jpg avec scaling comme home screen
    if (assets->gameBackground.id > 0)
    {
        float scaleX = (float)1600 / assets->gameBackground.width;
        float scaleY = (float)800 / assets->gameBackground.height;
        float scale = (scaleX > scaleY) ? scaleX : scaleY;
        
        int drawWidth = (int)(assets->gameBackground.width * scale);
        int drawHeight = (int)(assets->gameBackground.height * scale);
        int drawX = (1600 - drawWidth) / 2;
        int drawY = (800 - drawHeight) / 2;
        
        DrawTexturePro(
            assets->gameBackground,
            (Rectangle){0, 0, (float)assets->gameBackground.width, (float)assets->gameBackground.height},
            (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
            (Vector2){0, 0},
            0.0f,
            WHITE);
        
        DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 150});
    }
    else
    {
        DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 50});
    }
    
    // === TITLE CENTRÉ AVEC STYLE DOOM ===
    int titleY = 30;
    const char *title = "";
    int titleWidth = 1050;
    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 title,
                 (1600 - titleWidth) / 2 + 3, titleY + 3, 60, (Color){60, 0, 0, 255});
    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 title,
                 (1600 - titleWidth) / 2, titleY, 60, ORANGE);

    // === BOARD SANS PANEL ROUGE ===
    int boardY = 150;
    float slotRatio = 1.40f;
    int slotSize = (int)(130 * slotRatio);
    int slotSpacing = -50;  // Négatif pour superposer et compenser les bords de la texture
    int totalWidth = 12 * slotSize + 11 * slotSpacing;
    int startX = (1600 - totalWidth) / 2;

    Vector2 mp = GetMousePosition();

    for (int i = 0; i < 12; i++)
    {

        int x = startX + i * (slotSize + slotSpacing);

        // Utiliser la texture carres.png pour les slots
        if (assets->slotTexture.id > 0)
        {
            Color slotTint = WHITE;
            if (game && game->selectedSlot == i)
            {
                slotTint = (Color){255, 150, 100, 255};
            }
            
            DrawTexturePro(
                assets->slotTexture,
                (Rectangle){0, 0, assets->slotTexture.width, assets->slotTexture.height},
                (Rectangle){x, boardY, slotSize, slotSize},
                (Vector2){0, 0},
                0.0f,
                slotTint);
        }
        else
        {
            // Fallback si l'image n'existe pas
            Color slotColor = (Color){20, 20, 30, 255};
            if (game && game->selectedSlot == i)
            {
                slotColor = (Color){100, 50, 0, 255};
            }

            // Slot avec effet 3D et dégradé
            DrawRectangle(x + 3, boardY + 3, slotSize, slotSize, (Color){0, 0, 0, 150});
            DrawRectangleGradientV(x, boardY, slotSize, slotSize, 
                                  slotColor, (Color){slotColor.r / 2, slotColor.g / 2, slotColor.b / 2, 255});
            
            // Bordure interne dorée
            DrawRectangleLinesEx((Rectangle){x + 2, boardY + 2, slotSize - 4, slotSize - 4}, 
                                2, (Color){100, 80, 40, 200});
            // Bordure externe orange
            DrawRectangleLinesEx((Rectangle){x, boardY, slotSize, slotSize}, 3, (Color){180, 80, 20, 255});
        }

        Rectangle slotRect = {x, boardY, slotSize, slotSize};
        bool isHovered = CheckCollisionPointRec(mp, slotRect);

        if (game && isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            !game->gameOver && game->currentPlayer == 1)
        {
            if (game->selectedSlot == -1)
            {
                if (game->board[i] != 0)
                    game->selectedSlot = i;
            }
            else
            {
                if (MakeMove(game, game->selectedSlot, i))
                {
                    game->selectedSlot = -1;
                    CheckGameOver(game);
                }
                else if (game->board[i] != 0)
                    game->selectedSlot = i;
                else
                    game->selectedSlot = -1;
            }
        }

        if (game && game->board[i] != 0)
        {

            int coinIndex = abs(game->board[i]) - 1;

            if (coinIndex >= 0 && coinIndex < 6 &&
                assets->coinTextures[player->selectedCoin].id > 0)
            {
                float coinSize = 90 * slotRatio;
                
                // Surbrillance sur le coin au survol
                Color coinTint = WHITE;
                if (isHovered && !game->gameOver)
                {
                    coinTint = (Color){255, 255, 200, 255}; // Teinte jaune/dorée claire
                }
                
                DrawTexturePro(
                    assets->coinTextures[player->selectedCoin],
                    (Rectangle){0, 0,
                                assets->coinTextures[player->selectedCoin].width,
                                assets->coinTextures[player->selectedCoin].height},
                    (Rectangle){x + slotSize / 2 - coinSize / 2,
                                boardY + slotSize / 2 - coinSize / 2,
                                coinSize, coinSize},
                    (Vector2){0, 0},
                    0.0f,
                    coinTint);
            }
        }
    }

    // === STATUS MESSAGE AVEC CARD STYLE DOOM ===
    int msgCardY = 340;
    int msgCardW = 1200;
    int msgCardH = 100;
    int msgCardX = (1600 - msgCardW) / 2;
    
    if (!game->gameOver)
    {
        // Background card
        DrawRectangle(msgCardX, msgCardY, msgCardW, msgCardH, (Color){15, 5, 5, 230});
        DrawRectangleGradientV(msgCardX, msgCardY, msgCardW, msgCardH,
                              (Color){40, 10, 0, 180}, (Color){10, 5, 5, 230});
        DrawRectangleLinesEx((Rectangle){msgCardX, msgCardY, msgCardW, msgCardH},
                            4, (Color){255, 69, 0, 255});
        
        if (game->currentPlayer == 1)
        {
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "YOUR TURN",
                         msgCardX + 40, msgCardY + 15, 36, (Color){255, 200, 0, 255});
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "Click a coin, then click an empty slot to the left",
                         msgCardX + 40, msgCardY + 55, 24, (Color){200, 200, 200, 255});
        }
        else
        {
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "AI THINKING...",
                         msgCardX + msgCardW / 2 - 180, msgCardY + 30, 42, ORANGE);
        }
    }
    else
    {
        // Game Over message with larger card
        DrawRectangle(msgCardX, msgCardY, msgCardW, msgCardH, (Color){15, 5, 5, 230});
        DrawRectangleGradientV(msgCardX, msgCardY, msgCardW, msgCardH,
                              (Color){40, 10, 0, 180}, (Color){10, 5, 5, 230});
        DrawRectangleLinesEx((Rectangle){msgCardX, msgCardY, msgCardW, msgCardH},
                            5, (game->winner == 1) ? GREEN : RED);

        if (game->winner == 1)
        {
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "VICTORY!",
                         msgCardX + msgCardW / 2 - 130 + 3, msgCardY + 23, 56, (Color){0, 60, 0, 255});
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "VICTORY!",
                         msgCardX + msgCardW / 2 - 130, msgCardY + 20, 56, GREEN);
        }
        else
        {
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "DEFEAT!",
                         msgCardX + msgCardW / 2 - 110 + 3, msgCardY + 23, 56, (Color){60, 0, 0, 255});
            DrawDoomText(assets->doomFont, assets->fontLoaded,
                         "DEFEAT!",
                         msgCardX + msgCardW / 2 - 110, msgCardY + 20, 56, RED);
        }
    }

    Vector2 mousePos = GetMousePosition();

    float ratio = 0.7f;
    int btnWidth = (int)(375 * ratio);
    int btnHeight = (int)(350 * ratio);
    int padding = 40;

    Rectangle restartBtnRect = {1600 / 2 - btnWidth / 2, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle restartHitbox = GetCenteredHitbox(restartBtnRect, 0.4f);

    if (assets->btnRestart.id > 0)
    {
        Color restartTint = CheckCollisionPointRec(mousePos, restartHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnRestart,
            (Rectangle){0, 0, assets->btnRestart.width, assets->btnRestart.height},
            restartBtnRect,
            (Vector2){0, 0},
            0.0f,
            restartTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, restartHitbox))
        {
            ResetGame(game);
        }
    }

    Rectangle menuBtnRect = {1600 - btnWidth - padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle menuHitbox = GetCenteredHitbox(menuBtnRect, 0.4f);

    if (assets->btnMenu.id > 0)
    {
        Color menuTint = CheckCollisionPointRec(mousePos, menuHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnMenu,
            (Rectangle){0, 0, assets->btnMenu.width, assets->btnMenu.height},
            menuBtnRect,
            (Vector2){0, 0},
            0.0f,
            menuTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, menuHitbox))
        {
            *currentScreen = SCREEN_HOME;
        }
    }
}

/* ============================================================
   ======================== VICTORY SCREEN =====================
   ============================================================ */

void DrawVictoryScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, float *loadingProgress, GameSettings *settings)
{
    // Background b2.jpg avec scaling comme game screen
    if (assets->gameBackground.id > 0)
    {
        float scaleX = (float)1600 / assets->gameBackground.width;
        float scaleY = (float)800 / assets->gameBackground.height;
        float scale = (scaleX > scaleY) ? scaleX : scaleY;
        
        int drawWidth = (int)(assets->gameBackground.width * scale);
        int drawHeight = (int)(assets->gameBackground.height * scale);
        int drawX = (1600 - drawWidth) / 2;
        int drawY = (800 - drawHeight) / 2;
        
        DrawTexturePro(
            assets->gameBackground,
            (Rectangle){0, 0, (float)assets->gameBackground.width, (float)assets->gameBackground.height},
            (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
            (Vector2){0, 0},
            0.0f,
            WHITE);
        
        DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 150});
    }
    else
    {
        DrawRectangle(0, 0, 1600, 800, (Color){255, 100, 0, 30});
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "VICTORY",
                 (1600 - 400) / 2, 80, 100, GOLD);

    int centerX = 1600 / 2;
    int centerY = 300;

    // Afficher le coin sélectionné au centre
    int coinDisplaySize = 350;
    if (assets->coinTextures[player->selectedCoin].id > 0)
    {
        DrawTexturePro(
            assets->coinTextures[player->selectedCoin],
            (Rectangle){0, 0, assets->coinTextures[player->selectedCoin].width, assets->coinTextures[player->selectedCoin].height},
            (Rectangle){centerX - coinDisplaySize / 2, centerY - coinDisplaySize / 2, coinDisplaySize, coinDisplaySize},
            (Vector2){0, 0},
            0.0f,
            WHITE);
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "SOULS EARNED: +150",
                 centerX - 150, 420, 28, GOLD);

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "XP GAINED: +200",
                 centerX - 120, 455, 28, ORANGE);

    Vector2 mousePos = GetMousePosition();

    int btnWidth = 500;
    int btnHeight = 350;
    int padding = 40;

    Rectangle continueBtnRect = {1600 - btnWidth - padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle continueHitbox = GetCenteredHitbox(continueBtnRect, 0.4f);

    if (assets->btnContinue.id > 0)
    {
        Color continueTint = CheckCollisionPointRec(mousePos, continueHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnContinue,
            (Rectangle){0, 0, assets->btnContinue.width, assets->btnContinue.height},
            continueBtnRect,
            (Vector2){0, 0},
            0.0f,
            continueTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, continueHitbox))
        {
            settings->targetScreen = SCREEN_HOME;
            settings->isTransitioning = true;
        }
    }

    Rectangle retryBtnRect = {padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle retryHitbox = GetCenteredHitbox(retryBtnRect, 0.4f);

    if (assets->btnRetry.id > 0)
    {
        Color retryTint = CheckCollisionPointRec(mousePos, retryHitbox) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnRetry,
            (Rectangle){0, 0, assets->btnRetry.width, assets->btnRetry.height},
            retryBtnRect,
            (Vector2){0, 0},
            0.0f,
            retryTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, retryHitbox))
        {
            settings->targetScreen = SCREEN_LOADING;
            settings->isTransitioning = true;
            *loadingProgress = 0.0f;
        }
    }
}

/* ============================================================
   ======================== GAME OVER SCREEN ===================
   ============================================================ */

void DrawGameOverScreen(Assets *assets, PlayerData *player, GameScreen *currentScreen, float *loadingProgress, GameSettings *settings)
{
    // Background b2.jpg avec scaling comme game screen
    if (assets->gameBackground.id > 0)
    {
        float scaleX = (float)1600 / assets->gameBackground.width;
        float scaleY = (float)800 / assets->gameBackground.height;
        float scale = (scaleX > scaleY) ? scaleX : scaleY;
        
        int drawWidth = (int)(assets->gameBackground.width * scale);
        int drawHeight = (int)(assets->gameBackground.height * scale);
        int drawX = (1600 - drawWidth) / 2;
        int drawY = (800 - drawHeight) / 2;
        
        DrawTexturePro(
            assets->gameBackground,
            (Rectangle){0, 0, (float)assets->gameBackground.width, (float)assets->gameBackground.height},
            (Rectangle){(float)drawX, (float)drawY, (float)drawWidth, (float)drawHeight},
            (Vector2){0, 0},
            0.0f,
            WHITE);
        
        DrawRectangle(0, 0, 1600, 800, (Color){0, 0, 0, 150});
    }
    else
    {
        DrawRectangle(0, 0, 1600, 800, (Color){30, 0, 0, 100});
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "GAME OVER",
                 (1600 - 450) / 2, 100, 90, (Color){150, 0, 0, 255});

    int centerX = 1600 / 2;
    int centerY = 320;

    // Afficher le coin sélectionné au centre
    int coinDisplaySize = 350;
    if (assets->coinTextures[player->selectedCoin].id > 0)
    {
        DrawTexturePro(
            assets->coinTextures[player->selectedCoin],
            (Rectangle){0, 0, assets->coinTextures[player->selectedCoin].width, assets->coinTextures[player->selectedCoin].height},
            (Rectangle){centerX - coinDisplaySize / 2, centerY - coinDisplaySize / 2, coinDisplaySize, coinDisplaySize},
            (Vector2){0, 0},
            0.0f,
            WHITE);
    }

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "TIME SURVIVED: 2:34",
                 centerX - 150, 420, 26, (Color){200, 100, 100, 255});

    DrawDoomText(assets->doomFont, assets->fontLoaded,
                 "FINAL SCORE: 850",
                 centerX - 120, 455, 26, (Color){200, 100, 100, 255});

    Vector2 mousePos = GetMousePosition();

    int btnWidth = 500;
    int btnHeight = 350;
    int padding = 40;

    Rectangle retryBtnRect = {1600 - btnWidth - padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle retryHitbox2 = GetCenteredHitbox(retryBtnRect, 0.4f);

    if (assets->btnRetry.id > 0)
    {
        Color retryTint = CheckCollisionPointRec(mousePos, retryHitbox2) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnRetry,
            (Rectangle){0, 0, assets->btnRetry.width, assets->btnRetry.height},
            retryBtnRect,
            (Vector2){0, 0},
            0.0f,
            retryTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, retryHitbox2))
        {
            settings->targetScreen = SCREEN_LOADING;
            settings->isTransitioning = true;
            *loadingProgress = 0.0f;
        }
    }

    Rectangle menuBtnRect = {padding, 800 - btnHeight - padding, btnWidth, btnHeight};
    Rectangle menuHitbox2 = GetCenteredHitbox(menuBtnRect, 0.4f);

    if (assets->btnMenu.id > 0)
    {
        Color menuTint = CheckCollisionPointRec(mousePos, menuHitbox2) ? (Color){255, 200, 100, 255} : WHITE;
        DrawTexturePro(
            assets->btnMenu,
            (Rectangle){0, 0, assets->btnMenu.width, assets->btnMenu.height},
            menuBtnRect,
            (Vector2){0, 0},
            0.0f,
            menuTint);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mousePos, menuHitbox2))
        {
            settings->targetScreen = SCREEN_HOME;
            settings->isTransitioning = true;
        }
    }
}
