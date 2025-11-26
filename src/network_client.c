/**
 * @file network_client.c
 * @brief Implements the network client behavior for the No More Eternal game.
 *
 * This module provides a lightweight EMAP-based networking layer that handles
 * connection establishment, game joining, move transmission, message processing,
 * and clean disconnects. It maintains the client's state machine (disconnected,
 * connecting, in lobby, in game, game ended), handles non-blocking socket I/O,
 * and tracks turn ownership, pending acknowledgments, and player metadata.
 *
 * Functions:
 *  - NetworkClient_Init: Initializes structures and default state before use.
 *  - NetworkClient_Connect: Establishes a non-blocking connection, performs the
 *    handshake, and retrieves player info from the server.
 *  - NetworkClient_JoinGame: Sends a game join request and awaits acknowledgement.
 *  - NetworkClient_WaitForGame: Polls the lobby for a game start signal.
 *  - NetworkClient_SendMove: Validates and transmits a move, marking expectation
 *    of an acknowledgement.
 *  - NetworkClient_ProcessMessages: Non-blockingly processes incoming EMAP
 *    packets during gameplay, updating state and responding with ACKs.
 *  - NetworkClient_Disconnect: Gracefully tears down the connection and resets
 *    the runtime state.
 *  - NetworkClient_IsOurTurn / NetworkClient_GetState / NetworkClient_GetError:
 *    Utility getters for turn status, client state, and last error string.
 *
 * Sockets are set to non-blocking mode, and helper wrappers (emap_helper_*)
 * abstract protocol-specific formatting. Error strings capture the most recent
 * failure to aid diagnostics.
 */
/**
 * @brief Set a socket file descriptor to non-blocking mode.
 *
 * @param fd The socket file descriptor to modify.
 * @return 0 on success, -1 on failure.
 */

/**
 * @brief Receive a single EMAP message from the socket in non-blocking mode.
 *
 * @param sock The connected socket file descriptor.
 * @param msg_out Pointer to storage for the decoded EMAP message.
 * @return >=0 on success with the decoded message, -2 when no data is available, -1 on error.
 */

/**
 * @brief Initialize the NetworkClient structure to a known default state.
 *
 * @param client Pointer to the client to initialize.
 */

/**
 * @brief Establish a connection to the game server and perform the initial handshake.
 *
 * @param client Pointer to the NetworkClient to configure.
 * @param server_ip The IP address of the server to connect to.
 * @param port The port number to use for the connection.
 * @param username The username to present to the server.
 * @param player Pointer to the PlayerData structure to populate from the server response.
 * @return true on successful connection and handshake, false on failure (error_message is set).
 */

/**
 * @brief Send a request to join a game session on the server.
 *
 * @param client Pointer to the connected NetworkClient.
 * @return true when the game join request is acknowledged, false otherwise.
 */

/**
 * @brief Poll the server while waiting for the game to start from the lobby.
 *
 * @param client Pointer to the client in the lobby state.
 * @param game Pointer to the GameState to initialize when the game starts.
 * @return true while still waiting or on recoverable notifications, false when the game is ready (or on fatal error).
 */

/**
 * @brief Send a move to the server when it is the client’s turn.
 *
 * @param client Pointer to the active NetworkClient in a game.
 * @param coin_index Index of the coin being moved.
 * @param target_pos Position to move the coin to.
 * @return true when the move request was successfully sent, false on validation or send errors.
 */

/**
 * @brief Process incoming EMAP messages from the server during a game session.
 *
 * @param client Pointer to the client whose state will be updated.
 * @param game Pointer to the game state to keep in sync with the server.
 * @param player Pointer to the player data used when sending final updates.
 * @return true on success, false if a fatal network error occurs.
 */

/**
 * @brief Cleanly disconnect from the server, sending any final player updates if necessary.
 *
 * @param client Pointer to the NetworkClient to disconnect.
 * @param player Pointer to the player data to send before closing the connection (when applicable).
 */

/**
 * @brief Query whether it is currently the client’s turn to play.
 *
 * @param client Pointer to the active NetworkClient.
 * @return true if it is the client’s turn and the client is in a game, false otherwise.
 */

/**
 * @brief Retrieve the current network state of the client.
 *
 * @param client Pointer to the NetworkClient whose state is requested.
 * @return The current NetworkState enumeration value.
 */

/**
 * @brief Obtain the most recent network error message.
 *
 * @param client Pointer to the NetworkClient containing the error message.
 * @return A string describing the last network error, or an empty string if none.
 */
#include "network_client.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>
#include <libemap.h>

#define RECV_TIMEOUT_MS 100

// Helper to set socket to non-blocking mode
static int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

// Helper to receive with timeout (non-blocking)
static int recv_message_nonblocking(int sock, EMAP_Message *msg_out,
                                    uint8_t *raw_payload, uint16_t *raw_len,
                                    size_t raw_capacity) {
    // 1. Peek header to check if we have at least a full header (6 bytes)
    uint8_t header_buf[6];
    ssize_t peek_len = recv(sock, header_buf, sizeof(header_buf), MSG_PEEK);

    if (peek_len < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return -2; // No data available
        }
        return -1; // Error
    }
    
    if (peek_len < (ssize_t)sizeof(header_buf)) {
        return -2; // Partial header, wait for more
    }

    // 2. Decode payload length from header
    // Header layout: magic[2], version, code, size(uint16_t)
    // size is at offset 4
    uint16_t payload_len_net;
    memcpy(&payload_len_net, &header_buf[4], sizeof(uint16_t));
    uint16_t payload_len = ntohs(payload_len_net);

    // 3. Check if full packet (header + payload) is available
    size_t total_len = sizeof(header_buf) + payload_len;
    
    // We need to verify that 'total_len' bytes are available.
    // We can use MSG_PEEK with a larger buffer. 
    // Max payload is 1024, so 2048 is plenty safe.
    uint8_t peek_full[2048]; 
    if (total_len > sizeof(peek_full)) {
        // Should not happen given EMAP_MAX_PAYLOAD_SIZE, but handle safety
        return -1; 
    }

    ssize_t full_peek = recv(sock, peek_full, total_len, MSG_PEEK);
    
    if (full_peek < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) return -2;
        return -1;
    }
    
    if ((size_t)full_peek < total_len) {
        return -2; // Full packet not yet arrived
    }

    // 4. Full packet is available, safe to call emap_recv_packet
    // emap_recv_packet calls emap_recv_all which loops until it gets everything.
    // Since we verified it's in the kernel buffer, it should succeed without blocking/EAGAIN.
    
    uint8_t msg_type;
    void *payload = NULL;
    uint16_t decoded_len = 0;

    int result = emap_recv_packet(sock, &msg_type, &payload, &decoded_len);
    if (result < 0) {
        // This might happen if emap_recv_packet fails validation (magic bytes, etc)
        // In that case, it might have consumed bytes or not. 
        // If it returns -1, we assume fatal error or protocol mismatch.
        return -1; 
    }

    if (raw_payload && raw_len && raw_capacity > 0 && payload && decoded_len > 0) {
        size_t copy_len = decoded_len;
        if (copy_len > raw_capacity) {
            copy_len = raw_capacity;
        }
        memcpy(raw_payload, payload, copy_len);
        *raw_len = (uint16_t)copy_len;
    } else if (raw_len) {
        *raw_len = decoded_len;
    }

    result = emap_decode_msg(msg_type, payload, decoded_len, msg_out);
    if (result < 0 && msg_type == EMAP_MSG_GAME_STATE) {
        // The base decoder expects a zero-length payload, but we forward the raw snapshot.
        msg_out->type = EMAP_MSG_GAME_STATE;
        result = 0;
    }

    if (payload) {
        free(payload);
    }

    return result;
}

void NetworkClient_Init(NetworkClient *client) {
    client->socket_fd = -1;
    client->state = NET_DISCONNECTED;
    client->is_our_turn = false;
    client->waiting_for_ack = false;
    client->error_message[0] = '\0';
    client->player_id = 0;
}

bool NetworkClient_Connect(NetworkClient *client, const char *server_ip, int port,
                          const char *username, PlayerData *player) {
    // Create socket
    client->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client->socket_fd < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Failed to create socket: %s", strerror(errno));
        client->state = NET_ERROR;
        return false;
    }
    
    // Set non-blocking
    if (set_nonblocking(client->socket_fd) < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Failed to set non-blocking: %s", strerror(errno));
        close(client->socket_fd);
        client->socket_fd = -1;
        client->state = NET_ERROR;
        return false;
    }
    
    // Connect to server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Invalid server address: %s", server_ip);
        close(client->socket_fd);
        client->socket_fd = -1;
        client->state = NET_ERROR;
        return false;
    }
    
    client->state = NET_CONNECTING;
    
    int conn_result = connect(client->socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (conn_result < 0 && errno != EINPROGRESS) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Connection failed: %s", strerror(errno));
        close(client->socket_fd);
        client->socket_fd = -1;
        client->state = NET_ERROR;
        return false;
    }
    
    // For non-blocking, we need to wait for connection
    // In a real implementation, you'd use select/poll here
    // For simplicity, we'll set back to blocking for handshake
    fcntl(client->socket_fd, F_SETFL, fcntl(client->socket_fd, F_GETFL, 0) & ~O_NONBLOCK);
    
    // Send CONNECT message
    if (emap_helper_send_connect(client->socket_fd, username) < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Failed to send CONNECT message");
        close(client->socket_fd);
        client->socket_fd = -1;
        client->state = NET_ERROR;
        return false;
    }
    
    // Expect GENERAL_ACK
    EMAP_Message msg;
    int res;
    
    // Loop until we get a full message or error
    do {
        res = recv_message_nonblocking(client->socket_fd, &msg, NULL, NULL, 0);
    } while (res == -2);

    if (res < 0 ||
        msg.type != EMAP_MSG_GENERAL_ACK ||
        msg.data.general_ack.ack_type != EMAP_MESSAGE_ACK_OK) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Connection refused by server");
        close(client->socket_fd);
        client->socket_fd = -1;
        client->state = NET_ERROR;
        return false;
    }
    
    // Expect PLAYER_INFO from server
    do {
        res = recv_message_nonblocking(client->socket_fd, &msg, NULL, NULL, 0);
    } while (res == -2);

    if (res < 0 ||
        msg.type != EMAP_MSG_PLAYER_INFO) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Failed to receive player info");
        close(client->socket_fd);
        client->socket_fd = -1;
        client->state = NET_ERROR;
        return false;
    }
    
    // Update player data from server
    player->level = msg.data.player_info.level;
    player->xp = msg.data.player_info.progression;
    player->souls = msg.data.player_info.money;
    
    // Send ACK for PLAYER_INFO
    if (emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK) < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Failed to send ACK");
        close(client->socket_fd);
        client->socket_fd = -1;
        client->state = NET_ERROR;
        return false;
    }
    
    // Set back to non-blocking
    set_nonblocking(client->socket_fd);
    
    client->state = NET_CONNECTED;
    return true;
}

bool NetworkClient_JoinGame(NetworkClient *client) {
    if (client->state != NET_CONNECTED) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Not connected to server");
        return false;
    }
    
    // Send GAME_JOIN
    if (emap_helper_send_game_join(client->socket_fd) < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Failed to send GAME_JOIN");
        client->state = NET_ERROR;
        return false;
    }
    
    // Expect GENERAL_ACK (blocking for this critical step)
    fcntl(client->socket_fd, F_SETFL, fcntl(client->socket_fd, F_GETFL, 0) & ~O_NONBLOCK);
    
    EMAP_Message msg;
    int res;
    do {
        res = recv_message_nonblocking(client->socket_fd, &msg, NULL, NULL, 0);
    } while (res == -2);

    if (res < 0 ||
        msg.type != EMAP_MSG_GENERAL_ACK ||
        msg.data.general_ack.ack_type != EMAP_MESSAGE_ACK_OK) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Game join refused");
        set_nonblocking(client->socket_fd);
        client->state = NET_ERROR;
        return false;
    }
    
    set_nonblocking(client->socket_fd);
    client->state = NET_IN_LOBBY;
    return true;
}

bool NetworkClient_WaitForGame(NetworkClient *client, GameState *game) {
    if (client->state != NET_IN_LOBBY) {
        return false;
    }

    EMAP_Message msg;
    int result = recv_message_nonblocking(client->socket_fd, &msg, NULL, NULL, 0);

    if (result == -2) {
        return true; // Still waiting
    }

    if (result < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                 "Error while waiting for game");
        client->state = NET_ERROR;
        return false;
    }

    switch (msg.type) {
        case EMAP_MSG_GAME_WAIT:
            emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
            return true;

        case EMAP_MSG_GAME_START:
            client->is_our_turn = (msg.data.game_start.is_starting == EMAP_PLAY_YOUR_TURN);
            client->state = NET_IN_GAME;
            client->waiting_for_ack = false;

            memset(game->board, 0, sizeof(game->board));
            game->currentPlayer = client->is_our_turn ? 1 : -1;
            game->gameOver = false;
            game->winner = 0;
            game->selectedSlot = -1;
            
            printf("[CLIENT] Received GAME_START. Starting: %s\n", client->is_our_turn ? "YES" : "NO");

            emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
            return false;

        default:
            return true;
    }
}

bool NetworkClient_SendMove(NetworkClient *client, uint8_t coin_index, uint8_t target_pos) {
    if (client->state != NET_IN_GAME) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Not in game");
        return false;
    }
    
    if (!client->is_our_turn) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Not our turn");
        return false;
    }
    
    if (client->waiting_for_ack) {
        snprintf(client->error_message, sizeof(client->error_message),
                 "Awaiting previous move result");
        return false;
    }

    // Validation: coin_index must be > target_pos
    if (coin_index <= target_pos) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Invalid move: coin_index must be > target_pos");
        return false;
    }
    
    // Send MOVE
    if (emap_helper_send_move(client->socket_fd, coin_index, target_pos) < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Failed to send move");
        client->state = NET_ERROR;
        return false;
    }
    
    printf("[CLIENT] Sent MOVE: Coin %d -> Pos %d\n", coin_index, target_pos);
    
    client->waiting_for_ack = true;
    return true;
}

bool NetworkClient_ProcessMessages(NetworkClient *client, GameState *game, PlayerData *player) {
    if (client->state != NET_IN_GAME && client->state != NET_GAME_ENDED) {
        return true;
    }

    EMAP_Message msg;
    uint8_t raw_payload[64];
    uint16_t raw_len = 0;

    while (true) {
        raw_len = 0;
        int result = recv_message_nonblocking(client->socket_fd, &msg, raw_payload, &raw_len, sizeof(raw_payload));

        if (result == -2) {
            break; // No more data available right now
        }

        if (result < 0) {
            snprintf(client->error_message, sizeof(client->error_message),
                     "Error receiving message");
            client->state = NET_ERROR;
            return false;
        }

        switch (msg.type) {
            case EMAP_MSG_GENERAL_ACK:
                if (client->waiting_for_ack) {
                    if (msg.data.general_ack.ack_type == EMAP_MESSAGE_ACK_OK) {
                        client->waiting_for_ack = false;
                        printf("[CLIENT] Move ACKed OK\n");
                    } else {
                        snprintf(client->error_message, sizeof(client->error_message),
                                 "Move rejected by server");
                        client->waiting_for_ack = false;
                        printf("[CLIENT] Move REJECTED\n");
                    }
                }
                break;

            case EMAP_MSG_ILLEGAL_PLAY:
                snprintf(client->error_message, sizeof(client->error_message),
                         "Illegal move - try again");
                client->waiting_for_ack = false;
                emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
                printf("[CLIENT] Received ILLEGAL_PLAY\n");
                break;

            case EMAP_MSG_GAME_STATE:
                if (raw_len >= 12) {
                    printf("[CLIENT] Received GAME_STATE: ");
                    for (int i = 0; i < 12 && i < raw_len; ++i) {
                        game->board[i] = raw_payload[i] ? 1 : 0;
                        printf("%d ", game->board[i]);
                    }
                    printf("\n");
                    game->selectedSlot = -1;
                }
                break;

            case EMAP_MSG_PLAY:
                client->is_our_turn = (msg.data.play.play_type == EMAP_PLAY_YOUR_TURN);
                game->currentPlayer = client->is_our_turn ? 1 : -1;
                emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
                printf("[CLIENT] Received PLAY. My turn: %s\n", client->is_our_turn ? "YES" : "NO");
                break;

            case EMAP_MSG_GAME_END:
                game->gameOver = true;
                game->winner = (msg.data.game_end.has_won == EMAP_END_GAME_WIN) ? 1 : -1;
                client->state = NET_GAME_ENDED;
                emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
                break;

            case EMAP_MSG_PLAYER_INFO:
                player->level = msg.data.player_info.level;
                player->xp = msg.data.player_info.progression;
                player->souls = msg.data.player_info.money;
                emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
                break;

            default:
                // Ignore unsupported message types for now
                break;
        }
    }

    return true;
}

void NetworkClient_Disconnect(NetworkClient *client) {
    if (!client) {
        return;
    }

    if (client->socket_fd >= 0) {
        close(client->socket_fd);
        client->socket_fd = -1;
    }

    client->state = NET_DISCONNECTED;
    client->is_our_turn = false;
    client->waiting_for_ack = false;
    client->error_message[0] = '\0';
}

bool NetworkClient_IsOurTurn(NetworkClient *client) {
    return client->is_our_turn && client->state == NET_IN_GAME;
}

NetworkState NetworkClient_GetState(NetworkClient *client) {
    return client->state;
}

const char* NetworkClient_GetError(NetworkClient *client) {
    return client->error_message;
}
