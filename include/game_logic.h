#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "types.h"

// Initialiser le plateau de jeu
void InitGameBoard(GameState* game);

// Réinitialiser la partie
void ResetGame(GameState* game);

// Vérifier si un mouvement est valide
/**
 * @brief Determines whether a move from one slot to another is valid.
 *
 * @param game Pointer to the current game state.
 * @param fromSlot Index of the slot from which the move originates.
 * @param toSlot Index of the slot to which the move is targeted.
 * @return true if the move is valid according to the game rules; otherwise, false.
 */
bool IsValidMove(GameState* game, int fromSlot, int toSlot);

// Effectuer un mouvement
bool MakeMove(GameState* game, int fromSlot, int toSlot);

// Vérifier si la partie est terminée
void CheckGameOver(GameState* game);

// IA simple : jouer un coup aléatoire valide
void AIPlayTurn(GameState* game);

#endif // GAME_LOGIC_H
