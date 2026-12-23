#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *memset();
void fn_8019D208(void *);

void fn_8019D2C8(u8 *entity)
{
    u32 a = AT(u32, entity, 0x784);
    u32 b = AT(u32, entity, 0x788);
    u16 id = AT(u16, entity, 0x98);
    Game *game;
    memset(entity, 0, 0x1270);
    AT(u32, entity, 0x784) = a;
    AT(u32, entity, 0x788) = b;
    AT(u16, entity, 0x98) = id;
    entity[0x97] = 3;
    AT(u8 *, entity, 0x10C) = entity + 0xB90;
    AT(s32, entity, 0x110) = 0x20;
    fn_8019D208(entity);
    game = lbl_803381B0;
    AT(s16, entity, 0x7F4) = -1;
    AT(s16, entity, 0x7F6) = -1;
    AT(s32, entity, 0x7A8) = 1;
    AT(u16, entity, 0x1260) = AT(u16, game, 0x5245C);
    AT(u16, game, 0x5245C)++;
    entity[0x1266] = 5;
    entity[0x1267] = 2;
}
