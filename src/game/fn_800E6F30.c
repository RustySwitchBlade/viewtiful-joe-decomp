#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern void (*lbl_80225460[])(void *);

void fn_800E6F30(s32 on, s32 kind)
{
    s16 i;
    for (i = 0; i < AT(u32, lbl_803381B0, 0x34); i++) {
        u8 *entity = AT(u8 *, lbl_803381B0, 0x0) + i * 0xFA8;
        if ((AT(u32, entity, 0x8C) & 3) == 3) {
            u8 *owner = AT(u8 *, entity, 0x250);
            if (owner != 0) {
                if (owner[0x97] == 1) {
                    if (kind == 1) continue;
                } else if (kind == 0) {
                    continue;
                }
            }
            if (on) {
                AT(u32, entity, 0x8C) |= 0x400000;
            } else {
                AT(u32, entity, 0x8C) &= ~0x400000;
            }
            lbl_80225460[entity[0x94]](entity);
        }
    }
}
