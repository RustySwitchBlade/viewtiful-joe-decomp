#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8019D47C(void *);

u8 *fn_8019C8AC(u8 kind, s32 index)
{
    Game *game = lbl_803381B0;
    u8 *entity = 0;
    s16 count = AT(s16, game, 0x42);
    s32 i;
    if (index == -1) {
        for (i = 0; i < count; i++) {
            entity = AT(u8 *, lbl_803381B0, 0xC) + i * 0x7C8;
            if (!(AT(u32, entity, 0x8C) & 1)) break;
        }
    } else {
        i = index;
        entity = AT(u8 *, game, 0xC) + i * 0x7C8;
    }
    if (i < count) {
        fn_8019D47C(entity);
        entity[0x94] = kind;
        AT(s16, entity, 0x98) = i;
        return entity;
    }
    return 0;
}
