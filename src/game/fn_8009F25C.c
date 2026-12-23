#include "game.h"

typedef struct Ent9F25C {
    u8 pad0[0x98];
    s16 id98;
    u8 pad9A[0x784 - 0x9A];
    struct Ent9F25C *next784;
    struct Ent9F25C *prev788;
    u8 pad78C[0x1270 - 0x78C];
} Ent9F25C;

typedef struct {
    u8 pad0[0x4];
    Ent9F25C *pool;
    u8 pad8[0x38 - 0x8];
    u32 count;
    u8 pad3C[0xC78 - 0x3C];
    Ent9F25C *active;
    Ent9F25C *free;
} Game9F25C;

void *memset(void *, int, u32);

#define G ((Game9F25C *)lbl_803381B0)

void fn_8009F25C(void) {
    s16 i;
    s16 first;
    memset(G->pool, 0, G->count * sizeof(Ent9F25C));
    first = 1;
    for (i = first; i < G->count - 1; i++) {
        G->pool[i].id98 = i;
        G->pool[i].next784 = &G->pool[i + 1];
        G->pool[i + 1].prev788 = &G->pool[i];
    }
    G->pool[G->count - 1].id98 = G->count - 1;
    G->pool[first].prev788 = 0;
    G->pool[G->count - 1].next784 = 0;
    G->active = 0;
    G->free = &G->pool[first];
}
