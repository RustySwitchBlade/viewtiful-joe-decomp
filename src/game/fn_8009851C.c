#include "game.h"

void fn_800A3FB8(GameEntity *entity, s32 a);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_800C52FC(GameWorldObject *object, u32 flags, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w);
s32 fn_80129D10(s32 a, s32 b);
void fn_801921F0(GameEntity *entity, s32 a, GameVec3 *position, s32 *types, s32 count);

/* Clears state830. In state91 0 it also creates object 0x126 at vector19C raised by 100, raises the
 * entity by 100, hands eight object types to fn_801921F0 and moves on to the next state91. */
void fn_8009851C(GameEntity *e) {
    GameVec3 position;
    s32 types[8] = {0x37B, 0x37C, 0x37D, 0x37E, 0x37B, 0x37C, 0x37D, 0x37E};
    GameWorldObject *object;

    e->state830 = 0;
    if (e->state91 == 0) {
        position = e->vector19C;
        position.x += 0.0f;
        position.y += 100.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 8.0f, 0.0f, 0.0f);
        }
        position.x = e->transform.position.x;
        position.y = e->transform.position.y += 100.0f;
        position.z = e->transform.position.z;
        fn_801921F0(e, 0, &position, types, 8);
        fn_80129D10(0, 0x71);
        fn_800A3FB8(e, 0);
        e->state91++;
    }
}
