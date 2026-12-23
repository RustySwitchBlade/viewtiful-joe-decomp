#include "game.h"

/* A heap block; fn_800E3064 releases it. */
typedef struct Block {
    u32 size;            /* 0x00 */
    s32 extra;           /* 0x04: unused bytes after the block */
    u16 flags;           /* 0x08 */
    u32 address;         /* 0x0C */
    struct Block* next;  /* 0x10 */
    struct Block* prev;  /* 0x14 */
} Block;

typedef struct Heap {
    u8 pad0[0x580];
    u32 heapTop;
    u8 pad584[0x4E180 - 0x584];
    Block* used;
    Block* free;
} Heap;

#define HEAP ((Heap*)lbl_803381B0)
#define HEAP_END 0x817F8000
#define ALIGN32(x) (((x) + 0x1F) & ~0x1F)

/* Takes a block from the free list and gives it `size` bytes: at heapTop if nothing is in use yet,
 * otherwise after the first used block with enough room behind it. Returns NULL if there is none.
 */
Block* fn_800E2F00(u32 size) {
    Block* block = HEAP->free;
    Block* at = HEAP->used;

    if (block != NULL) {
        if (at == NULL) {
            block->address = ALIGN32(HEAP->heapTop);
            if (HEAP->used == NULL) {
                block->extra = (HEAP_END - (block->address + size)) & ~0x1F;
            }
            HEAP->free = HEAP->free->next;
            HEAP->free->prev = NULL;
            /* Both arms store NULL; the original still tests the list head here. */
            if (HEAP->used != NULL) {
                block->prev = NULL;
                block->next = at;
            } else {
                block->prev = NULL;
                block->next = NULL;
            }
            HEAP->used = block;
        } else {
            while (at != NULL) {
                if ((u32)at->extra >= size && at->extra > 0) {
                    break;
                }
                at = at->next;
            }
            if (at == NULL) {
                return NULL;
            }
            if ((u32)at->extra < size || at->address + at->size > HEAP_END) {
                return NULL;
            }
            block->address = at->address + ALIGN32(at->size);
            block->extra = (at->extra - size) & ~0x1F;
            at->extra = 0;
            HEAP->free = HEAP->free->next;
            if (HEAP->free != NULL) {
                HEAP->free->prev = NULL;
            }
            block->prev = at;
            block->next = at->next;
            if (at->next != NULL) {
                at->next->prev = block;
            }
            at->next = block;
        }
        block->size = size;
        block->flags |= 1;
    }
    return block;
}
