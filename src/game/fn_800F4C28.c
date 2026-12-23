#include "game.h"

void *memset(void *, int, unsigned long);

typedef struct Item {
    u8 pad0[0x8C];
    u32 flags;
    u8 pad90[0x8];
    s16 id;
    u8 pad9A[0x784 - 0x9A];
    struct Item *next;
    struct Item *prev;
    u8 pad78C[0xA88 - 0x78C];
} Item;

typedef struct Pool {
    u8 pad0[0x8];
    Item *items;
    u8 padC[0x3C - 0xC];
    u32 count;
    u16 count16;
    u8 pad42[0xC84 - 0x42];
    Item *free;
    Item *head;
} Pool;

void fn_800F4C28(void)
{
    Pool *h;
    s16 i;
    Pool *g;
    memset(((Pool *)lbl_803381B0)->items, 0, ((Pool *)lbl_803381B0)->count * sizeof(Item));
    g = (Pool *)lbl_803381B0;
    for (i = 0; i < g->count - 1; i++) {
        g->items[i].id = i;
        g->items[i].flags = 0;
        g->items[i].next = &g->items[i + 1];
        g->items[i + 1].prev = &g->items[i];
    }
    h = (Pool *)lbl_803381B0;
    h->items[0].prev = 0;
    h->items[h->count - 1].id = h->count - 1;
    h->items[h->count - 1].next = 0;
    h->free = 0;
    h->head = h->items;
}
