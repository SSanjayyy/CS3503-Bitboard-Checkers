#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "board.h"
#include "moves.h"
#include "bitops.h"
#include "io.h"

static void help(){
    puts("Commands:");
    puts("  move  : e.g., b6-a5  or  c3-e5");
    puts("  show  : reprint board");
    puts("  save <path>");
    puts("  load <path>");
    puts("  bits  : print bitboards (debug)");
    puts("  help  : this help");
    puts("  quit");
}

static void printBits(const GameState* g){
    puts("P1 men (o):");   PrintHex64(g->p1_men);   // or PrintBinary64(g->p1_men);
    puts("P1 kings(K):");  PrintHex64(g->p1_kings);
    puts("P2 men (x):");   PrintHex64(g->p2_men);
    puts("P2 kings(Q):");  PrintHex64(g->p2_kings);
}

int main(){
    GameState g; InitGame(&g);
    puts("=== Bitboard Checkers ===");
    PrintBoardPretty(&g);
    help();

    char line[128];
    while(1){
        printf("\nP%d> ", g.turn); fflush(stdout);
        if(!fgets(line,sizeof(line),stdin)) break;

        // trim
        size_t n=strlen(line); while(n&& (line[n-1]=='\n'||line[n-1]=='\r')) line[--n]=0;

        if(strcmp(line,"quit")==0) break;
        else if(strcmp(line,"show")==0){ PrintBoardPretty(&g); }
        else if(strncmp(line,"save ",5)==0){
            if(SaveGame(&g, line+5)) puts("Saved."); else puts("Save failed.");
        }
        else if(strncmp(line,"load ",5)==0){
            if(LoadGame(&g, line+5)) { puts("Loaded."); PrintBoardPretty(&g); }
            else puts("Load failed.");
        }
        else if(strcmp(line,"help")==0) help();
        else if(strcmp(line,"bits")==0) printBits(&g);
        else {
            int from,to;
            if(ParseMove(line,&from,&to)){
                if(MakeMove(&g,from,to)){
                    PrintBoardPretty(&g);
                    int w=CheckWin(&g);
                    if(w){ printf("Player %d wins!\n", w); break; }
                } else puts("Illegal move.");
            } else {
                puts("Unknown command or bad move. Type 'help'.");
            }
        }
    }
    puts("Goodbye.");
    return 0;
}