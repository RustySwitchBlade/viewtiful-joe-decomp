#include "game.h"
#include "game_entity.h"

GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
s32 fn_80129D10(s32, s32);

/* Copies vector19C from owner1060, spawns five objects of type 0x126 around it, calls fn_80129D10(0, 0x71) and sets bit
   31 of flags7A8. */
void fn_8006E61C(GameEntity *e)
{
    GameVec3 position;
    GameWorldObject *object;

    e->vector19C = e->owner1060->vector19C;

    position = e->vector19C;
    position.x += 0.0f;
    position.y += 100.0f;
    position.z += 0.0f;
    object = fn_800C513C(0x126, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 15.0f, 0.0f, 0.0f);
    }

    position = e->vector19C;
    position.x += 200.0f;
    position.y += 60.0f;
    position.z += 0.0f;
    object = fn_800C513C(0x126, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
    }

    position = e->vector19C;
    position.x += -200.0f;
    position.y += 60.0f;
    position.z += 0.0f;
    object = fn_800C513C(0x126, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
    }

    position = e->vector19C;
    position.x += 0.0f;
    position.y += 60.0f;
    position.z += 200.0f;
    object = fn_800C513C(0x126, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
    }

    position = e->vector19C;
    position.x += 0.0f;
    position.y += 60.0f;
    position.z += -200.0f;
    object = fn_800C513C(0x126, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
    }

    fn_80129D10(0, 0x71);
    e->flags7A8 |= 0x80000000;
}
