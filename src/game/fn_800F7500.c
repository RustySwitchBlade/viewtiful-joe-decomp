#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_80338204;
extern void (*lbl_802261DC[])(void *);
s32 fn_800DDBAC(s32, void *, void **, s16 *);

void fn_800F7500(u8 *entity)
{
    s16 part;
    u8 *hit;
    lbl_80338204 = AT(f32, lbl_803381B0, 0x52484);
    fn_800DDBAC(3, entity, (void **)&hit, &part);
    if (AT(f32, entity, 0x64) > AT(f32, entity, 0x2E0)) AT(f32, entity, 0x64) = AT(f32, entity, 0x2E0);
    AT(f32, entity, 0x64) = AT(f32, lbl_803381B0, 0x52424);
    if (AT(f32, entity, 0x64) < AT(f32, entity, 0x2D4) - (AT(f32, hit, 0x8) - AT(f32, hit, 0x20))) {
        AT(f32, entity, 0x64) = AT(f32, entity, 0x2D4) - (AT(f32, hit, 0x8) - AT(f32, hit, 0x20));
    }
    lbl_802261DC[entity[0x90]](entity);
}
