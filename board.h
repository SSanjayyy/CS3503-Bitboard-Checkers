#ifndef BOARD_H
#define BOARD_H
#include <stdint.h>

typedef struct {
    uint64_t p1_men;
    uint64_t p1_kings;
    uint64_t p2_men;
    uint64_t p2_kings;
    int turn; // 1 = Player1 , 2 = Player2 
} GameState;

// dark squares (usable) mask a1 dark, alternating
extern const uint64_t DARK_MASK;

void InitGame(GameState* g);
void PrintBoardPretty(const GameState* g);
int  SquareOccupied(const GameState* g, int pos);
int  CurrentPlayer(const GameState* g);
int  OtherPlayer(const GameState* g);
int  IsKingAt(const GameState* g, int pos);
void PromoteIfNeeded(GameState* g); // after each move
int  CheckWin(const GameState* g);  // 0 none, 1 P1 wins, 2 P2 wins

// save/load
int  SaveGame(const GameState* g, const char* path);
int  LoadGame(GameState* g, const char* path);

// helpers
int  CoordToIndex(char fileChar, int rankNum); // 'a'..'h', 1..8 -> 0..63, a1=0
void IndexToCoord(int idx, char* out2);        // prints like "a1"
#endif