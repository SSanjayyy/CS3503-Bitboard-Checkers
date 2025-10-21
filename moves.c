#include "moves.h"
#include "bitops.h"
#include <string.h>
#include <ctype.h>

// is this square dark (usable)?
static int isDark(int idx){
    int r=idx/8, c=idx%8;
    return ((r+c)&1)==0;   // 
}
static int ownedBy(const GameState* g, int idx, int player){
    uint64_t m=1ULL<<idx;
    if(player==1) return ( (g->p1_men|g->p1_kings) & m )!=0;
    else          return ( (g->p2_men|g->p2_kings) & m )!=0;
}
static int isKing(const GameState* g, int idx){
    return IsKingAt(g, idx);
}
static void moveBit(uint64_t* bb, int from, int to){
    *bb = ClearBit(*bb, from);
    *bb = SetBit(*bb, to);
}

int ParseMove(const char* s, int* fromIdx, int* toIdx){
    // expects "b6-a5" or with 'x' also ok
    if(!s) return 0;
    char f1=0,f2=0, dash=0; int r1=0,r2=0;
    // minimal tolerant parse
    int i=0;
    while(s[i] && isspace((unsigned char)s[i])) ++i;
    if(!s[i] || !isalpha((unsigned char)s[i])) return 0; f1=tolower(s[i++]);
    if(!isdigit((unsigned char)s[i])) return 0; r1=s[i++]-'0';
    while(s[i] && (s[i]=='-'||s[i]=='x'||s[i]=='>')) { dash=s[i++]; break; }
    if(!s[i] || !isalpha((unsigned char)s[i])) return 0; f2=tolower(s[i++]);
    if(!isdigit((unsigned char)s[i])) return 0; r2=s[i++]-'0';
    int a=CoordToIndex(f1,r1), b=CoordToIndex(f2,r2);
    if(a<0||b<0) return 0;
    *fromIdx=a; *toIdx=b; return 1;
}

int MakeMove(GameState* g, int from, int to){
    if(from<0||from>63||to<0||to>63) return 0;
    if(!isDark(from)||!isDark(to)) return 0;
    if(SquareOccupied(g, to)) return 0;
    if(!ownedBy(g, from, g->turn)) return 0;

    int dr = (to/8) - (from/8);
    int dc = (to%8) - (from%8);
    if(dr==0 || (dc!=1 && dc!=-1 && dc!=2 && dc!=-2)) return 0;
    int absdr = dr<0?-dr:dr;
    int abcdc = dc<0?-dc:dc;
    if(absdr!=1 && absdr!=2) return 0;
    if(absdr==1 && abcdc!=1) return 0; // simple step must be diagonal by 1
    if(absdr==2 && abcdc!=2) return 0; // capture step size

    int king = isKing(g, from);
    // directio P1 moves up , P2 moves down 
    if(!king){
        if(g->turn==1 && dr<0) return 0;
        if(g->turn==2 && dr>0) return 0;
    }

    // identify which bitboard to move from
    uint64_t *men, *kings, *omen, *okings;
    if(g->turn==1){ men=&g->p1_men; kings=&g->p1_kings; omen=&g->p2_men; okings=&g->p2_kings; }
    else          { men=&g->p2_men; kings=&g->p2_kings; omen=&g->p1_men; okings=&g->p1_kings; }

    uint64_t mfrom = 1ULL<<from;
    int movingKing = ((*kings) & mfrom) != 0;

    // simple move
    if(absdr==1){
        if(((*men) & mfrom)){ moveBit(men, from, to); }
        else { moveBit(kings, from, to); }
    } else {
        // capture remove midpoint if opponent there
        int mid = from + (dr/2)*8 + (dc/2);
        uint64_t mmid = 1ULL<<mid;
        if( !(((*omen)|(*okings)) & mmid) ) return 0; // must be opponent piece
        // move piece
        if(((*men) & mfrom)){ moveBit(men, from, to); }
        else { moveBit(kings, from, to); }
        // remove captured
        if((*omen)&mmid) *omen = ClearBit(*omen, mid);
        else             *okings = ClearBit(*okings, mid);
    }

    PromoteIfNeeded(g);
    g->turn = OtherPlayer(g);
    return 1;
}