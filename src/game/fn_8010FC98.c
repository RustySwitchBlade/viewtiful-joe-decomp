#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct SlashEntry {
    u32 id;
    f32 x;
    f32 y;
    f32 z;
} SlashEntry;

extern SlashEntry lbl_80227440[];

void fn_8010FC98(GameEntity *hero, u32 n, u8 *fx)
{
    u8 *info;

    if (fx == NULL) {
        return;
    }
    AT(u32, fx, 0x10C) = 0x01040100;
    AT(f32, fx, 0xB4) = 180.0f;
    AT(u32, fx, 0xD0) |= 0x80000000;
    info = fx + 0x114;
    if (n > 17) {
        AT(f32, fx, 0x98) = 2.0f;
    } else if (n == 6 || n == 15) {
        AT(f32, fx, 0x98) = 1.8f;
    }
    AT(f32, fx, 0x9C) = 0.02f;
    if (AT(f32, hero, 0x2EC) == 3.1415927f) {
        AT(f32, fx, 0x230) = -lbl_80227440[n].x;
        AT(u32, fx, 0xD0) |= 4;
    } else {
        AT(f32, fx, 0x230) = lbl_80227440[n].x;
    }
    AT(f32, fx, 0x234) = lbl_80227440[n].y;
    AT(f32, fx, 0x238) = lbl_80227440[n].z;
    if (n % 9 == 7) {
        AT(s16, fx, 0xD4) = 100;
    } else {
        AT(s16, fx, 0xD4) = n % 9 == 0 ? 80 : -1;
    }
    if (n - 9 <= 8) {
        AT(s16, fx, 0xD4) = -1;
        AT(f32, fx, 0x98) = 1.6f;
    }
    AT(u32, info, 0) = 1;
    info[4] = hero->kind90;
    info[5] = hero->state91;
    info[6] = hero->state92;
    info[7] = hero->state93;
}
