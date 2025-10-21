#ifndef MOVES_H
#define MOVES_H
#include "board.h"

// Parse "b6-a5" or "c3-e5" (capture). returns 1 on success.
int ParseMove(const char* s, int* fromIdx, int* toIdx);
// Apply move if legal. Returns 1 if applied, 0 if illegal.
int MakeMove(GameState* g, int fromIdx, int toIdx);

#endif