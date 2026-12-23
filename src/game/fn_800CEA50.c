#include "game.h"

extern void PSVECAdd(void *, void *, void *);
extern const f32 lbl_80200F54[];

void fn_800CEA50(GameEntity *e) {
    u8 *entity = (u8 *)e;
    f32 current;
    f32 limit;

    if (*(u32 *)((u8 *)lbl_803381B0 + 0xAA4) & 0x40000000) {
        *(u32 *)(entity + 0xD0) &= ~0x1000;
    } else {
        *(u32 *)(entity + 0xD0) |= 1;
    }
    if ((*(u32 *)((u8 *)lbl_803381B0 + 0xA70) & 0x08000010) == 0x08000000) {
        *(u32 *)(entity + 0xD0) &= ~0x1000;
    }
    PSVECAdd(entity + 0x74, entity + 0x80, entity + 0x74);
    current = *(f32 *)(entity + 0x98) + *(f32 *)(entity + 0x9C);
    limit = lbl_80200F54[0];
    *(f32 *)(entity + 0x98) = current;
    if (current < limit) {
        *(f32 *)(entity + 0x98) = limit;
    }
    entity[0xA5]++;
    if (entity[0xA5] > 0x15) {
        entity[0xA4]++;
    }
}
