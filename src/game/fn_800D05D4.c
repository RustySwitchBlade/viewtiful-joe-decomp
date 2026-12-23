#include "game.h"
#include "game_entity.h"
#include "game_math.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

int fn_800EA708(GameEntity **entities, u32 flags, int limit);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32 x);
void fn_8018DD1C(GameEntity *);
void fn_8018D940(GameEntity *, s32, s32);

s32 fn_800D05D4(void *effect)
{
    GameEntity *list[256];
    u8 *cell = (u8 *)effect + 0x114;
    GameEntity *e;
    s32 hit;
    s32 count;
    s16 i;

    if (AT(f32, effect, 0x98) >= 1.0f) {
        hit = 0;
        count = fn_800EA708(list, 0x22003, 0x100080);
        for (i = 0; i < count; i++) {
            e = list[i];
            if (AT(u8, e, 0x97) == 1 || AT(u8, e, 0x97) == 3) {
                if (sqrtf(fn_800E90A4((GameVec3 *)(AT(u8 *, e, 0x84) + 0xA0), (GameVec3 *)((u8 *)effect + 0x40))) < 50.0f) {
                    if (AT(u32, cell, 0x18) & 1) {
                        fn_8018DD1C(e);
                    }
                    if (AT(u32, cell, 0x18) & 0x10) {
                        fn_8018D940(e, 1, 0);
                    }
                    hit = 1;
                }
            }
        }
        if (hit) {
            AT(u32, cell, 0x18) |= 0x20000000;
            AT(u8, effect, 0xA5) = 3;
            return 1;
        }
    }
    return 0;
}
