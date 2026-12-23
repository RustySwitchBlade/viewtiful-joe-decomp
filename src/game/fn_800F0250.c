#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);

void fn_800F0250(GameEntity *e)
{
    u8 *owner = AT(u8 *, e, 0x250);

    switch (AT(u8, e, 0x91)) {
    case 0:
        fn_800E348C(e, 0, 0, 1, 0);
        AT(u8, e, 0x91)++;
        break;
    case 1:
        fn_800E36CC(e);
        break;
    }
    if (owner != 0 && owner[0x97] == 1) {
        if (AT(u32, lbl_803381B0, 0xA74) & 0x20000000) {
            AT(f32, e, 0x64) = 18.0f;
        } else {
            AT(f32, e, 0x64) = 0.0f;
        }
    }
    if (owner != 0 && owner[0x97] == 1) {
        if ((AT(u32, owner, 0x8C) & 4) && !(AT(u32, lbl_803381B0, 0xA80) & 0x80000)
            && AT(u8, lbl_803381B0, 0x52432)) {
            e->flags8C |= 4;
        } else {
            e->flags8C &= ~4;
        }
    }
}
