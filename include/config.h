#ifndef CONFIG_H
#define CONFIG_H

#include "types.h"
#include <stdbool.h>

// Structure pour stocker la configuration du client
typedef struct {
    // Audio
    float musicVolume;
    float sfxVolume;
    bool musicEnabled;
    
    // Player
    char playerName[32];
    int playerLevel;
    int playerXP;
    int playerMaxXP;
    int playerSouls;
    int selectedCoin;
    
    // Network
    char serverIP[64];
    int serverPort;
    char username[32];
    
    // Game
    bool showFPS;
    bool coinOwned[6];
} ClientConfig;

// Fonctions pour charger/sauvegarder la configuration
bool LoadConfig(ClientConfig *config, const char *filename);
bool SaveConfig(const ClientConfig *config, const char *filename);
void InitDefaultConfig(ClientConfig *config);

#endif // CONFIG_H
