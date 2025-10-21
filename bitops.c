#include "bitops.h"
#include <stdio.h>

uint64_t SetBit(uint64_t v, int pos){ if(pos<0||pos>63) return v; return v | (1ULL<<pos); }
uint64_t ClearBit(uint64_t v, int pos){ if(pos<0||pos>63) return v; return v & ~(1ULL<<pos); }
uint64_t ToggleBit(uint64_t v, int pos){ if(pos<0||pos>63) return v; return v ^ (1ULL<<pos); }
int GetBit(uint64_t v, int pos){ if(pos<0||pos>63) return 0; return (int)((v>>pos)&1ULL); }

int CountBits(uint64_t v){
    int c=0; while(v){ v &= (v-1); ++c; } return c;
}
uint64_t ShiftLeft(uint64_t v, int k){ return (k<0)?ShiftRight(v,-k):(k>63?0ULL:(v<<k)); }
uint64_t ShiftRight(uint64_t v, int k){ return (k<0)?ShiftLeft(v,-k):(k>63?0ULL:(v>>k)); }

void PrintBinary64(uint64_t v){
    for(int r=7;r>=0;--r){
        for(int c=7;c>=0;--c){
            int pos=r*8+c;
            putchar(((v>>pos)&1ULL)?'1':'0');
        }
        putchar('\n');
    }
}
void PrintHex64(uint64_t v){ printf("0x%016llX\n",(unsigned long long)v); }