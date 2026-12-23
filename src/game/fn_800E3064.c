#include "game.h"

typedef struct Block {
    s32 size;            /* 0x00 */
    s32 extra;           /* 0x04 */
    u16 flags;           /* 0x08 */
    s32 value0C;         /* 0x0C */
    struct Block* next;  /* 0x10 */
    struct Block* prev;  /* 0x14 */
} Block;

void fn_800E3064(Block* block) {
    Block* prev = block->prev;
    Block* tail = *(Block**)((u8*)lbl_803381B0 + 0x4E184);

    if (prev != NULL) {
        prev->extra = (prev->extra + block->size + block->extra) & ~0x1F;
        block->prev->next = block->next;
    } else {
        Block* head = *(Block**)((u8*)lbl_803381B0 + 0x4E180);
        if (head != NULL) {
            *(Block**)((u8*)lbl_803381B0 + 0x4E180) = head->next;
        }
    }
    if (block->next != NULL) {
        block->next->prev = block->prev;
    }
    {
        s32 zero = 0;
        block->value0C = zero;
        block->extra = zero;
        block->size = zero;
        block->flags = zero;
    }
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = block;
    block->prev = tail;
    block->next = NULL;
}
