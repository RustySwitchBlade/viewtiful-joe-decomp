#include "game.h"

typedef struct Header { s32 pad0; s32 offsets[5]; } Header;
typedef struct Archive { u8 pad0[8]; u8 *base; } Archive;
typedef struct Row { u16 v[128]; } Row;
typedef struct Work {
    u8 pad0[0x73C];
    Header *header;
    Row *table740;
    u8 *table744;
    u8 *table748;
    u8 *table74C;
    u8 *table750;
} Work;

void fn_80128D38(Work *w, Archive *arc, u16 *key) {
    Header *header = (Header *)arc->base;
    w->header = header;
    w->table740 = (Row *)(arc->base + header->offsets[0]);
    w->table740 += *key >> 8;
    w->table744 = arc->base + header->offsets[1];
    w->table744 += w->table740->v[((u8 *)key)[1]] * 0x18;
    w->table748 = arc->base + header->offsets[2];
    w->table748 += *(s32 *)(w->table744 + 0x10) * 0x50;
    w->table74C = arc->base + header->offsets[3];
    w->table74C += *(s32 *)(w->table744 + 0x14) * 0x10;
    w->table750 = arc->base + header->offsets[4];
    w->table750 += *(u16 *)(w->table74C + 0xC) * 0x2E;
}
