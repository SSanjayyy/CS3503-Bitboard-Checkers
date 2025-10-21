#ifndef BITOPS_H
#define BITOPS_H
#include <stdint.h>

uint64_t SetBit(uint64_t v, int pos);
uint64_t ClearBit(uint64_t v, int pos);
uint64_t ToggleBit(uint64_t v, int pos);
int      GetBit(uint64_t v, int pos);
int      CountBits(uint64_t v);
uint64_t ShiftLeft(uint64_t v, int k);
uint64_t ShiftRight(uint64_t v, int k);
void     PrintBinary64(uint64_t v);
void     PrintHex64(uint64_t v);

#endif