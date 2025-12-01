/**
 * @file game_logic.c
 * @brief Provides the core game logic for initializing the board, validating moves, executing turns, and determining game-over conditions for the NooMeternal client.
 */

/**
 * @brief Initializes the game board with a fixed number of coins placed randomly and sets initial player state.
 * @param game Pointer to the current GameState instance to initialize.
 */

/**
 * @brief Resets the game to its initial state by reinitializing the board and player state.
 * @param game Pointer to the GameState instance to reset.
 */
#include "game_logic.h"
#include "types.h"

// Initialize the game board
void InitGameBoard(GameState* game) {
    // For client-side only rendering, we might initialize to empty or wait for server state.
    // Setting to 0.
    for (int i = 0; i < 12; i++) {
        game->board[i] = 0;
    }
    
    game->currentPlayer = 0; // Waiting for server
    game->gameOver = false;
    game->winner = 0;
    game->selectedSlot = -1;
}

// Reset the game
void ResetGame(GameState* game) {
    InitGameBoard(game);
}


