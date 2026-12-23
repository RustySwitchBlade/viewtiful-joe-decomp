#include "game.h"
#include "game_entity.h"
#include "game_math.h"

GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
u32 fn_8019D630(void);

void fn_800BF128(GameEntity *e, GameVec3 *pos, GameVec3 *vel)
{
    GameWorldObject *o = fn_800C503C(0x248, 0, e->value84, 0);

    if (o) {
        fn_800C52FC(o, 0x8000, 0xF0, 0x10, 0, 0.96f, 5.0f, 0.0f, 0.0f);
        o->flags10C = 0x02000007;
        o->flagsD0 |= 0x80;
        o->position90.x = pos->x;
        o->position90.y = pos->y;
        o->position90.z = pos->z;
        o->vector74 = *vel;
        if (fn_8019D630() & 1) {
            o->flagsD0 |= 2;
        }
        if (fn_8019D630() & 1) {
            o->flagsD0 |= 4;
        }
    }
}
