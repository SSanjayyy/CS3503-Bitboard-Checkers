#include "board.h"
#include "bitops.h"
#include <stdio.h>

const uint64_t DARK_MASK =
    0x55AA55AA55AA55AAULL ^ 0xFFFFFFFFFFFFFFFFULL; // or simply pattern of dark squares
// Simpler & explicit: dark squares are those with (row+col)%2==0 given a1 dark.
// We'll compute legality on the fly as needed.

static inline uint64_t allPieces(const GameState* g){
    return g->p1_men | g->p1_kings | g->p2_men | g->p2_kings;
}

void InitGame(GameState* g){
    *g = (GameState){0,0,0,0,1};
    // rows 0..2 = Player 1 (bottom), rows 5..7 = Player 2 (top)
    for(int r=0;r<3;++r){
        for(int c=0;c<8;++c){
            if(((r+c)&1)==0){ int idx=r*8+c; g->p1_men = SetBit(g->p1_men, idx); }
        }
    }
    for(int r=5;r<8;++r){
        for(int c=0;c<8;++c){
            if(((r+c)&1)==0){ int idx=r*8+c; g->p2_men = SetBit(g->p2_men, idx); }
        }
    }
}

static char pieceAt(const GameState* g, int idx){
    uint64_t m = 1ULL<<idx;
    if(g->p1_kings & m) return 'K';
    if(g->p1_men & m)   return 'o';
    if(g->p2_kings & m) return 'Q';
    if(g->p2_men & m)   return 'x';
    return '.';
}

void PrintBoardPretty(const GameState* g){
    puts("\n    a  b  c  d  e  f  g  h");
    puts("   ------------------------");
    for(int r=7;r>=0;--r){
        printf("%d |", r+1);
        for(int c=0;c<8;++c){
            int idx=r*8+c;
            char ch = pieceAt(g, idx);
            if(((r+c)&1)==0) printf(" %c ", ch);
            else             printf("   "); // light square
        }
        printf("| %d\n", r+1);
    }
    puts("   ------------------------");
    puts("    a  b  c  d  e  f  g  h");
    printf("Turn: Player %d  (o/K = P1 up, x/Q = P2 down)\n", g->turn);
}

int SquareOccupied(const GameState* g, int pos){
    return GetBit(allPieces(g), pos);
}
int CurrentPlayer(const GameState* g){ return g->turn; }
int OtherPlayer(const GameState* g){ return g->turn==1?2:1; }

int IsKingAt(const GameState* g, int pos){
    uint64_t m=1ULL<<pos;
    return (g->p1_kings|g->p2_kings) & m ? 1:0;
}

void PromoteIfNeeded(GameState* g){
    // P1 reaches row 7 -> king; P2 reaches row 0 -> king
    uint64_t p1_back = 0xFFULL<<56;
    uint64_t p2_back = 0xFFULL<<0;
    uint64_t p1_promote = g->p1_men & p1_back;
    uint64_t p2_promote = g->p2_men & p2_back;
    g->p1_men   &= ~p1_promote; g->p1_kings |= p1_promote;
    g->p2_men   &= ~p2_promote; g->p2_kings |= p2_promote;
}

int CheckWin(const GameState* g){
    int p1 = CountBits(g->p1_men|g->p1_kings);
    int p2 = CountBits(g->p2_men|g->p2_kings);
    if(p2==0) return 1;
    if(p1==0) return 2;
    return 0;
}

int SaveGame(const GameState* g, const char* path){
    FILE* f=fopen(path,"w"); if(!f) return 0;
    fprintf(f,"%llu %llu %llu %llu %d\n",
        (unsigned long long)g->p1_men,
        (unsigned long long)g->p1_kings,
        (unsigned long long)g->p2_men,
        (unsigned long long)g->p2_kings,
        g->turn);
    fclose(f); return 1;
}
int LoadGame(GameState* g, const char* path){
    FILE* f=fopen(path,"r"); if(!f) return 0;
    unsigned long long a,b,c,d; int t;
    if(fscanf(f,"%llu %llu %llu %llu %d",&a,&b,&c,&d,&t)!=5){ fclose(f); return 0; }
    g->p1_men=a; g->p1_kings=b; g->p2_men=c; g->p2_kings=d; g->turn=t; fclose(f); return 1;
}

int CoordToIndex(char file, int rank){
    if(file<'a'||file>'h'||rank<1||rank>8) return -1;
    int c=file-'a', r=rank-1;
    return r*8 + c;
}
void IndexToCoord(int idx, char* out2){
    int r=idx/8, c=idx%8;
    out2[0] = 'a'+c; out2[1] = '1'+r; // caller can add NUL if needed
}