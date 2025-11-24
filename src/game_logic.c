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
    for (int i = 0; i < 12; i++) {
        game->board[i] = 0;
    }
    
    srand(time(NULL));
    
    // Placer 5 coins aléatoirement sur le plateau
    int coinsPlaced = 0;
    while (coinsPlaced < 5) {
        int pos = rand() % 12;
        if (game->board[pos] == 0) {
            game->board[pos] = coinsPlaced + 1;
            coinsPlaced++;
        }
    }
    
    game->currentPlayer = 1;  // Le joueur commence
    game->gameOver = false;
    game->winner = 0;
    game->selectedSlot = -1;
}

// Réinitialiser la partie
void ResetGame(GameState* game) {
    InitGameBoard(game);
}

// Vérifier si un mouvement est valide
// Règle : on peut déplacer un coin uniquement vers la gauche, sans sauter par-dessus un autre coin
bool IsValidMove(GameState* game, int fromSlot, int toSlot) {
    // Vérifications de base
    if (fromSlot < 0 || fromSlot >= 12 || toSlot < 0 || toSlot >= 12) {
        return false;
    }
    
    // Il doit y avoir un coin à déplacer
    if (game->board[fromSlot] == 0) {
        return false;
    }
    
    // La case de destination doit être vide
    if (game->board[toSlot] != 0) {
        return false;
    }
    
    // On ne peut déplacer que vers la gauche
    if (toSlot >= fromSlot) {
        return false;
    }
    
    // On ne peut pas sauter par-dessus un autre coin
    for (int i = toSlot + 1; i < fromSlot; i++) {
        if (game->board[i] != 0) {
            return false;
        }
    }
    
    return true;
}

// Effectuer un mouvement
bool MakeMove(GameState* game, int fromSlot, int toSlot) {
    if (!IsValidMove(game, fromSlot, toSlot)) {
        return false;
    }
    
    // Déplacer le coin
    game->board[toSlot] = game->board[fromSlot];
    game->board[fromSlot] = 0;
    
    // Changer de joueur
    game->currentPlayer *= -1;
    
    return true;
}

// Vérifier si la partie est terminée
// Le jeu se termine quand un joueur ne peut plus faire de mouvement
void CheckGameOver(GameState* game) {
    bool hasValidMove = false;
    
    // Vérifier s'il reste des mouvements possibles
    for (int from = 0; from < 12; from++) {
        if (game->board[from] != 0) {
            for (int to = 0; to < from; to++) {
                if (IsValidMove(game, from, to)) {
                    hasValidMove = true;
                    break;
                }
            }
            if (hasValidMove) break;
        }
    }
    
    if (!hasValidMove) {
        game->gameOver = true;
        // Le joueur qui ne peut pas jouer perd
        game->winner = -game->currentPlayer;
    }
}

// IA simple : jouer un coup aléatoire valide
void AIPlayTurn(GameState* game) {
    // Collecter tous les mouvements possibles
    int validMoves[144][2]; // Max 12*12 mouvements possibles
    int moveCount = 0;
    
    for (int from = 0; from < 12; from++) {
        if (game->board[from] != 0) {
            for (int to = 0; to < from; to++) {
                if (IsValidMove(game, from, to)) {
                    validMoves[moveCount][0] = from;
                    validMoves[moveCount][1] = to;
                    moveCount++;
                }
            }
        }
    }
    
    // Choisir un mouvement aléatoire
    if (moveCount > 0) {
        int choice = rand() % moveCount;
        MakeMove(game, validMoves[choice][0], validMoves[choice][1]);
    }
}
