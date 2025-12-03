#ifndef NETWORK_CLIENT_H
#define NETWORK_CLIENT_H

#include "types.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Network connection states for the client
 */
typedef enum {
    NET_DISCONNECTED,      // Not connected
    NET_CONNECTING,        // Attempting connection
    NET_CONNECTED,         // Connected, waiting for handshake
    NET_IN_LOBBY,          // In lobby, waiting for game
    NET_IN_GAME,           // Currently playing
    NET_GAME_ENDED,        // Game finished
    NET_ERROR              // Error state
} NetworkState;

/**
 * @brief Client network context
 */
typedef struct NetworkClient {
    int socket_fd;              // Socket file descriptor
    NetworkState state;         // Current connection state
    bool is_our_turn;           // Is it our turn to play?
    bool waiting_for_ack;       // Waiting for acknowledgment after a move
    char error_message[256];    // Last error message
    uint8_t player_id;          // Our player ID (if assigned)
} NetworkClient;

/**
 * @brief Initialize the network client
 * 
 * @param client Pointer to NetworkClient structure
 */
void NetworkClient_Init(NetworkClient *client);

/**
 * @brief Connect to the game server
 * 
 * @param client Pointer to NetworkClient structure
 * @param server_ip Server IP address
 * @param port Server port
 * @param username Player username
 * @param player Player data for initial sync
 * @return true if connection successful, false otherwise
 */
bool NetworkClient_Connect(NetworkClient *client, const char *server_ip, int port, 
                          const char *username, PlayerData *player);

/**
 * @brief Join a game (enter matchmaking)
 * 
 * @param client Pointer to NetworkClient structure
 * @return true if join request sent successfully
 */
bool NetworkClient_JoinGame(NetworkClient *client);

/**
 * @brief Wait for game to start (non-blocking poll)
 * 
 * @param client Pointer to NetworkClient structure
 * @param game Pointer to GameState to update when game starts
 * @return true if still waiting, false if game started or error
 */
bool NetworkClient_WaitForGame(NetworkClient *client, GameState *game);

/**
 * @brief Send a move to the server
 * 
 * @param client Pointer to NetworkClient structure
 * @param coin_index Index of the coin to move (from board)
 * @param target_pos Target position for the coin
 * @return true if move sent successfully
 */
bool NetworkClient_SendMove(NetworkClient *client, uint8_t coin_index, uint8_t target_pos);

/**
 * @brief Send a shop action (purchase/equip) to the server.
 *
 * @param client Active network client (must be NET_CONNECTED).
 * @param action EMAP shop action type.
 * @param skin_index Target skin slot.
 * @return true when the request was sent, false otherwise.
 */
bool NetworkClient_SendShopAction(NetworkClient *client, uint8_t action, uint8_t skin_index);

/**
 * @brief Process incoming messages (non-blocking)
 * 
 * @param client Pointer to NetworkClient structure
 * @param game Pointer to GameState to update
 * @param player Pointer to PlayerData to update
 * @return true if processing successful, false on error
 */
bool NetworkClient_ProcessMessages(NetworkClient *client, GameState *game, PlayerData *player);

/**
 * @brief Close the socket and reset the client state.
 *
 * @param client Pointer to NetworkClient structure
 */
void NetworkClient_Disconnect(NetworkClient *client);

/**
 * @brief Check if it's our turn to play
 * 
 * @param client Pointer to NetworkClient structure
 * @return true if it's our turn
 */
bool NetworkClient_IsOurTurn(NetworkClient *client);

/**
 * @brief Get current network state
 * 
 * @param client Pointer to NetworkClient structure
 * @return Current NetworkState
 */
NetworkState NetworkClient_GetState(NetworkClient *client);

/**
 * @brief Get last error message
 * 
 * @param client Pointer to NetworkClient structure
 * @return Error message string
 */
const char* NetworkClient_GetError(NetworkClient *client);

#endif // NETWORK_CLIENT_H
