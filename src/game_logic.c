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

/**
 * @brief Determines whether moving a coin from one slot to another is valid according to the game rules.
 * @param game Pointer to the current GameState instance.
 * @param fromSlot Index of the source slot containing the coin to move.
 * @param toSlot Index of the destination slot to move the coin into.
 * @return true if the move is valid, false otherwise.
 */

/**
 * @brief Attempts to perform a validated move, updating the board and switching the active player.
 * @param game Pointer to the current GameState instance.
 * @param fromSlot Source slot index from which to move the coin.
 * @param toSlot Destination slot index for the coin move.
 * @return true if the move was executed, false if it was invalid.
 */

/**
 * @brief Checks whether the current player has any valid moves remaining, updating the game-over state and winner accordingly.
 * @param game Pointer to the current GameState instance.
 */

/**
 * @brief Executes a simple AI turn by selecting and performing a random valid move from the current state.
 * @param game Pointer to the current GameState instance.
 */
#include "game_logic.h"
#include <stdlib.h>
#include <time.h>

// Initialiser le plateau de jeu avec 5 coins au milieu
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

// Réinitialiser la partie
void ResetGame(GameState* game) {
    InitGameBoard(game);
}

// Vérifier si un mouvement est valide
// DEPRECATED: Logic moved to server
bool IsValidMove(GameState* game, int fromSlot, int toSlot) {
    return false; // Client should not validate
}

// Effectuer un mouvement
// DEPRECATED: Logic moved to server
bool MakeMove(GameState* game, int fromSlot, int toSlot) {
    return false; // Client should not execute moves locally
}

// Vérifier si la partie est terminée
// DEPRECATED: Logic moved to server
void CheckGameOver(GameState* game) {
    // Client waits for server GAME_END message
}

// IA simple : jouer un coup aléatoire valide
// DEPRECATED: Logic moved to server
void AIPlayTurn(GameState* game) {
    // No local AI
}

