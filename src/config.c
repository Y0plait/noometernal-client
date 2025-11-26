/**
 * @brief Initialize the client configuration with default values.
 *
 * This function sets reasonable defaults for the audio, player, network, and game
 * settings stored within the provided ClientConfig structure. It is typically
 * called when no configuration file could be loaded or when resetting settings
 * to a known state.
 *
 * @param config Pointer to the ClientConfig structure to initialize.
 */

/**
 * @brief Load the client configuration from an INI file.
 *
 * The function attempts to read the configuration from the specified file. If the
 * file does not exist or cannot be opened, it falls back to loading default values
 * via InitDefaultConfig and returns false. Otherwise, it parses sections and keys
 * to populate the ClientConfig structure and returns true on success.
 *
 * @param config Pointer to the ClientConfig structure to populate.
 * @param filename Path to the INI file to load.
 * @return true if the configuration was successfully loaded, false if defaults were used.
 */

/**
 * @brief Save the client configuration to an INI file.
 *
 * This function writes the current configuration held within the ClientConfig structure
 * to the provided filename using an INI-style format grouped by logical sections. It
 * reports success via the return value and logs an error message if the file could not be opened.
 *
 * @param config Pointer to the ClientConfig structure to persist.
 * @param filename Path to the INI file to write.
 * @return true if the configuration was successfully saved, false otherwise.
 */
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Initialiser la configuration avec des valeurs par défaut
void InitDefaultConfig(ClientConfig *config)
{
    // Audio
    config->musicVolume = 0.5f;
    config->sfxVolume = 0.7f;
    config->musicEnabled = true;
    
    // Player
    strncpy(config->playerName, "SLAYER", sizeof(config->playerName) - 1);
    config->playerLevel = 1;
    config->playerXP = 350;
    config->playerMaxXP = 1000;
    config->playerSouls = 666;
    config->selectedCoin = 0;
    
    // Network
    strncpy(config->serverIP, "127.0.0.1", sizeof(config->serverIP) - 1);
    config->serverPort = 5001;
    strncpy(config->username, "Player", sizeof(config->username) - 1);
    
    // Game
    config->showFPS = false;
    config->coinOwned[0] = true;
    for (int i = 1; i < 6; i++)
        config->coinOwned[i] = false;
}

// Charger la configuration depuis un fichier INI
bool LoadConfig(ClientConfig *config, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Config file not found, using defaults: %s\n", filename);
        InitDefaultConfig(config);
        return false;
    }
    
    char line[256];
    char section[64] = "";
    
    while (fgets(line, sizeof(line), file))
    {
        // Enlever le retour à la ligne
        line[strcspn(line, "\r\n")] = 0;
        
        // Ignorer les lignes vides et les commentaires
        if (line[0] == '\0' || line[0] == ';' || line[0] == '#')
            continue;
        
        // Détecter une section [Section]
        if (line[0] == '[')
        {
            char *end = strchr(line, ']');
            if (end)
            {
                *end = '\0';
                strncpy(section, line + 1, sizeof(section) - 1);
            }
            continue;
        }
        
        // Parser une ligne clé=valeur
        char *equals = strchr(line, '=');
        if (!equals)
            continue;
        
        *equals = '\0';
        char *key = line;
        char *value = equals + 1;
        
        // Enlever les espaces au début/fin
        while (*key == ' ' || *key == '\t') key++;
        while (*value == ' ' || *value == '\t') value++;
        
        // Parser selon la section
        if (strcmp(section, "Audio") == 0)
        {
            if (strcmp(key, "MusicVolume") == 0)
                config->musicVolume = atof(value);
            else if (strcmp(key, "SFXVolume") == 0)
                config->sfxVolume = atof(value);
            else if (strcmp(key, "MusicEnabled") == 0)
                config->musicEnabled = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
        }
        else if (strcmp(section, "Player") == 0)
        {
            if (strcmp(key, "Name") == 0)
                strncpy(config->playerName, value, sizeof(config->playerName) - 1);
            else if (strcmp(key, "Level") == 0)
                config->playerLevel = atoi(value);
            else if (strcmp(key, "XP") == 0)
                config->playerXP = atoi(value);
            else if (strcmp(key, "MaxXP") == 0)
                config->playerMaxXP = atoi(value);
            else if (strcmp(key, "Souls") == 0)
                config->playerSouls = atoi(value);
            else if (strcmp(key, "SelectedCoin") == 0)
                config->selectedCoin = atoi(value);
        }
        else if (strcmp(section, "Network") == 0)
        {
            if (strcmp(key, "ServerIP") == 0)
                strncpy(config->serverIP, value, sizeof(config->serverIP) - 1);
            else if (strcmp(key, "ServerPort") == 0)
                config->serverPort = atoi(value);
            else if (strcmp(key, "Username") == 0)
                strncpy(config->username, value, sizeof(config->username) - 1);
        }
        else if (strcmp(section, "Game") == 0)
        {
            if (strcmp(key, "ShowFPS") == 0)
                config->showFPS = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
            else if (strncmp(key, "CoinOwned", 9) == 0)
            {
                int idx = atoi(key + 9); // CoinOwned0, CoinOwned1, etc.
                if (idx >= 0 && idx < 6)
                    config->coinOwned[idx] = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
            }
        }
    }
    
    fclose(file);
    printf("Config loaded from: %s\n", filename);
    return true;
}

// Sauvegarder la configuration dans un fichier INI
bool SaveConfig(const ClientConfig *config, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (!file)
    {
        printf("ERROR: Could not save config to: %s\n", filename);
        return false;
    }
    
    // Section Audio
    fprintf(file, "[Audio]\n");
    fprintf(file, "MusicVolume=%.2f\n", config->musicVolume);
    fprintf(file, "SFXVolume=%.2f\n", config->sfxVolume);
    fprintf(file, "MusicEnabled=%s\n\n", config->musicEnabled ? "true" : "false");
    
    // Section Player
    fprintf(file, "[Player]\n");
    fprintf(file, "Name=%s\n", config->playerName);
    fprintf(file, "Level=%d\n", config->playerLevel);
    fprintf(file, "XP=%d\n", config->playerXP);
    fprintf(file, "MaxXP=%d\n", config->playerMaxXP);
    fprintf(file, "Souls=%d\n", config->playerSouls);
    fprintf(file, "SelectedCoin=%d\n\n", config->selectedCoin);
    
    // Section Network
    fprintf(file, "[Network]\n");
    fprintf(file, "ServerIP=%s\n", config->serverIP);
    fprintf(file, "ServerPort=%d\n", config->serverPort);
    fprintf(file, "Username=%s\n\n", config->username);
    
    // Section Game
    fprintf(file, "[Game]\n");
    fprintf(file, "ShowFPS=%s\n", config->showFPS ? "true" : "false");
    for (int i = 0; i < 6; i++)
    {
        fprintf(file, "CoinOwned%d=%s\n", i, config->coinOwned[i] ? "true" : "false");
    }
    
    fclose(file);
    printf("Config saved to: %s\n", filename);
    return true;
}
