#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "types.h"

// Initialiser le plateau de jeu
void InitGameBoard(GameState* game);

// Réinitialiser la partie
void ResetGame(GameState* game);

// Vérifier si un mouvement est valide
bool IsValidMove(GameState* game, int fromSlot, int toSlot);

// Effectuer un mouvement
bool MakeMove(GameState* game, int fromSlot, int toSlot);

// Vérifier si la partie est terminée
void CheckGameOver(GameState* game);

// IA simple : jouer un coup aléatoire valide
void AIPlayTurn(GameState* game);

#endif // GAME_LOGIC_H
