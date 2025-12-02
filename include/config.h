#ifndef CONFIG_H
#define CONFIG_H

#include "types.h"
#include <stdbool.h>

// Structure pour stocker la configuration du client
/**
 * @brief Configuration settings persisted between game sessions for the client.
 * 
 * Only local preferences that outlive a session are stored here: audio levels,
 * network endpoint hints, and lightweight display toggles. Player progression
 * now lives entirely on the server.
 *
 * @param musicVolume Master volume level for music playback.
 * @param sfxVolume Master volume level for sound effects.
 * @param musicEnabled Toggles music playback on or off.
 * @param serverIP Null-terminated string containing the target server’s IP address.
 * @param serverPort TCP/UDP port used to connect to the server.
 * @param showFPS Enables or disables the on-screen frames-per-second counter.
 */
typedef struct {
    float musicVolume;
    float sfxVolume;
    bool musicEnabled;

    char serverIP[64];
    int serverPort;

    bool showFPS;
} ClientConfig;

// Fonctions pour charger/sauvegarder la configuration
bool LoadConfig(ClientConfig *config, const char *filename);
bool SaveConfig(const ClientConfig *config, const char *filename);
void InitDefaultConfig(ClientConfig *config);

#endif // CONFIG_H
