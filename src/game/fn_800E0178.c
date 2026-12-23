#include "game.h"

extern void fn_800E01F8(void);
void fn_800E0178(void) {
    struct { GameEntity *items[128]; u8 pad[0x200]; } work;
    s16 i;
    s32 count;
    if (lbl_803381B0->flagsA80 & 0x400) return;
    count = fn_800EA708(work.items, 3, 0x80);
    for (i = 0; i < count; i++) {
        register GameEntity *entity __asm__("r3") = work.items[i];
        if (entity->flags8C & 0x800) fn_800E01F8();
    }
}
