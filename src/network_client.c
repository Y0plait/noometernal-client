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

// Include EMAP library
#include "../lib/emap-lib/include/libemap.h"

#define RECV_TIMEOUT_MS 100

// Helper to set socket to non-blocking mode
static int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

// Helper to receive with timeout (non-blocking)
static int recv_message_nonblocking(int sock, EMAP_Message *msg_out) {
    uint8_t msg_type;
    void *payload = NULL;
    uint16_t payload_len = 0;
    
    int result = emap_recv_packet(sock, &msg_type, &payload, &payload_len);
    if (result < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return -2; // No data available
        }
        return -1; // Error
    }
    
    result = emap_decode_msg(msg_type, payload, payload_len, msg_out);
    if (payload) free(payload);
    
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
    if (recv_message_nonblocking(client->socket_fd, &msg) < 0 ||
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
    if (recv_message_nonblocking(client->socket_fd, &msg) < 0 ||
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
    if (recv_message_nonblocking(client->socket_fd, &msg) < 0 ||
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
    int result = recv_message_nonblocking(client->socket_fd, &msg);
    
    if (result == -2) {
        // No data available, still waiting
        return true;
    }
    
    if (result < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Error while waiting for game");
        client->state = NET_ERROR;
        return false;
    }
    
    if (msg.type == EMAP_MSG_GAME_WAIT) {
        // Still waiting, send ACK
        emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
        return true;
    }
    
    if (msg.type == EMAP_MSG_GAME_START) {
        // Game is starting!
        client->is_our_turn = (msg.data.game_start.is_starting == EMAP_PLAY_YOUR_TURN);
        client->state = NET_IN_GAME;
        
        // Initialize game state
        game->currentPlayer = client->is_our_turn ? 1 : -1;
        game->gameOver = false;
        game->winner = 0;
        
        return false; // Game started, stop waiting
    }
    
    return true;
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
    
    client->waiting_for_ack = true;
    return true;
}

bool NetworkClient_ProcessMessages(NetworkClient *client, GameState *game, PlayerData *player) {
    if (client->state != NET_IN_GAME && client->state != NET_GAME_ENDED) {
        return true;
    }
    
    EMAP_Message msg;
    int result = recv_message_nonblocking(client->socket_fd, &msg);
    
    if (result == -2) {
        // No data available
        return true;
    }
    
    if (result < 0) {
        snprintf(client->error_message, sizeof(client->error_message),
                "Error receiving message");
        client->state = NET_ERROR;
        return false;
    }
    
    // Process message based on type
    switch (msg.type) {
        case EMAP_MSG_GENERAL_ACK:
            if (client->waiting_for_ack) {
                if (msg.data.general_ack.ack_type == EMAP_MESSAGE_ACK_OK) {
                    client->waiting_for_ack = false;
                } else {
                    snprintf(client->error_message, sizeof(client->error_message),
                            "Move rejected by server");
                }
            }
            break;
            
        case EMAP_MSG_ILLEGAL_PLAY:
            snprintf(client->error_message, sizeof(client->error_message),
                    "Illegal move - try again");
            client->waiting_for_ack = false;
            // Send ACK
            emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
            break;
            
        case EMAP_MSG_GAME_STATE:
            // Update game state (server sends board state)
            // For now, just acknowledge
            emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
            break;
            
        case EMAP_MSG_PLAY:
            // It's now our turn (or opponent's)
            client->is_our_turn = (msg.data.play.play_type == EMAP_PLAY_YOUR_TURN);
            game->currentPlayer = client->is_our_turn ? 1 : -1;
            emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
            break;
            
        case EMAP_MSG_GAME_END:
            // Game has ended
            game->gameOver = true;
            game->winner = (msg.data.game_end.has_won == EMAP_END_GAME_WIN) ? 1 : -1;
            client->state = NET_GAME_ENDED;
            
            // Send ACK
            emap_helper_send_ack(client->socket_fd, EMAP_MESSAGE_ACK_OK);
            
            // Send updated player info
            uint8_t skins[6] = {1, 0, 0, 0, 0, 0}; // Placeholder
            emap_helper_send_player_info(client->socket_fd,
                                        player->level,
                                        player->xp,
                                        player->souls,
                                        skins, 6);
            
            // Expect final ACK
            EMAP_Message ack_msg;
            recv_message_nonblocking(client->socket_fd, &ack_msg);
            break;
            
        default:
            // Unknown message type
            break;
    }
    
    return true;
}

void NetworkClient_Disconnect(NetworkClient *client, PlayerData *player) {
    if (client->socket_fd >= 0) {
        // Send final player info if in game ended state
        if (client->state == NET_GAME_ENDED) {
            uint8_t skins[6] = {1, 0, 0, 0, 0, 0}; // Placeholder
            emap_helper_send_player_info(client->socket_fd,
                                        player->level,
                                        player->xp,
                                        player->souls,
                                        skins, 6);
            
            // Wait for ACK
            EMAP_Message msg;
            recv_message_nonblocking(client->socket_fd, &msg);
        }
        
        close(client->socket_fd);
        client->socket_fd = -1;
    }
    
    client->state = NET_DISCONNECTED;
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
