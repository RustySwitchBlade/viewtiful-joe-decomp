#include "game.h"

typedef struct Src {
    u8 pad[0x3A];
    u8 bytes[7];
    u8 pad41;
    u16 h42;
    u16 h44;
    u16 h46;
    u16 mask;
} Src;

typedef struct Dst {
    u8 pad[0x14];
    u16 mask;
    u8 pad16[4];
    s8 bytes[7];
    u8 pad21;
    u16 h22;
    u16 h24;
    u16 h26;
} Dst;

void fn_801267AC(Src *src, Dst *dst) {
    dst->h22 = 0;
    dst->h24 = 0;
    dst->h26 = 0;
    
    dst->bytes[6] = -1;
    dst->bytes[0] = -1;
    dst->bytes[1] = -1;
    dst->bytes[2] = -1;
    dst->bytes[3] = -1;
    dst->bytes[4] = -1;
    __asm__ volatile("" ::: "memory");
    dst->bytes[5] = -1;
    __asm__ volatile("" ::: "memory");
    dst->mask = src->mask;
    if (dst->mask & 1) dst->bytes[0] = src->bytes[0];
    if (dst->mask & 2) dst->bytes[1] = src->bytes[1];
    if (dst->mask & 4) dst->bytes[2] = src->bytes[2];
    if (dst->mask & 8) dst->bytes[3] = src->bytes[3];
    if (dst->mask & 0x10) dst->bytes[4] = src->bytes[4];
    if (dst->mask & 0x20) dst->bytes[5] = src->bytes[5];
    if (dst->mask & 0x40) dst->bytes[6] = src->bytes[6];
    if (dst->mask & 0x80) dst->h22 = src->h42;
    if (dst->mask & 0x100) dst->h24 = src->h44;
    if (dst->mask & 0x400) dst->h26 = src->h46;
}
