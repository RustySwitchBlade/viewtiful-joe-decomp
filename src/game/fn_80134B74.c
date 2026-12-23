#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80134C38(void *);
void fn_8018A744(void *, s32);
void *memset();

void fn_80134B74(u8 *entity)
{
    u8 *player = (u8 *)&lbl_802C6280;
    u8 step = entity[0x91];
    switch (step) {
    case 0:
        entity[0x91]++;
        break;
    case 1:
        fn_80134C38(entity);
        break;
    case 2: {
        s32 keep;
        AT(u32, player, 0x8C) |= 0x1000;
        AT(u32, lbl_803381B0, 0x114) |= 0x2000;
        fn_8018A744(entity, 0);
        keep = AT(s32, entity, 0x200);
        memset(entity, 0, 0x208);
        entity[0x90] = step;
        AT(s32, entity, 0x200) = keep;
        AT(s32, entity, 0x8C) = 3;
        break;
    }
    }
}
