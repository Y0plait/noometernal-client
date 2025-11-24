#ifndef CONFIG_H
#define CONFIG_H

#include "types.h"
#include <stdbool.h>

// Structure pour stocker la configuration du client
/**
 * @brief Configuration settings persisted between game sessions for the client.
 * 
 * Contains parameters for audio, player progression, network connection, and
 * game display features.
 *
 * @param musicVolume Master volume level for music playback.
 * @param sfxVolume Master volume level for sound effects.
 * @param musicEnabled Toggles music playback on or off.
 * @param playerName Null-terminated string storing the player’s display name.
 * @param playerLevel Numerical representation of the player’s current level.
 * @param playerXP Current experience points accumulated by the player.
 * @param playerMaxXP Experience points required to reach the next level.
 * @param playerSouls Currency or resource tracked for the player.
 * @param selectedCoin Index of the currently selected coin asset.
 * @param serverIP Null-terminated string containing the target server’s IP address.
 * @param serverPort TCP/UDP port used to connect to the server.
 * @param username Null-terminated string used for network authentication or identification.
 * @param showFPS Enables or disables the on-screen frames-per-second counter.
 * @param coinOwned Array flags indicating ownership status of each coin variant.
 */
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
