#include "game.h"

typedef struct {
    u16 pad;
    u16 id;
} Filter9FF98;

typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0x5258C - 0xA78];
    Filter9FF98 filters[16];
    u32 masks[16];
    s16 count;
} Game9FF98;

typedef struct {
    u8 pad0[0xD0];
    u32 flagsD0;
    u8 padD4[0x110 - 0xD4];
    void *callback110;
} Obj9FF98;

void fn_800C37E0(void);
int fn_800C3358(void *, int);

#define G ((Game9FF98 *)lbl_803381B0)

s32 fn_8009FF98(Obj9FF98 *obj, u32 mask) {
    s16 i;
    if (!(G->flagsA70 & 8) || obj->callback110 == (void *)fn_800C37E0 ||
        (!(G->flagsA74 & 0x02000000) && (obj->flagsD0 & 0x08000000))) {
        return 0;
    }
    for (i = 0; i < G->count; i++) {
        u8 *sub = (u8 *)G + 0x50000;
        if (fn_800C3358(obj, *(u16 *)(sub + (i << 2) + 0x258E)) && (mask & G->masks[i])) {
            goto block;
        }
    }
    if (!(mask & 2)) {
        if (!(mask & 4)) {
        block:
            obj->flagsD0 |= 0x08000000;
            return 0;
        }
    }
    return 1;
}
