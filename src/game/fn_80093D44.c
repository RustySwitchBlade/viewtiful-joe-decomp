#include "game.h"
#include "game_entity.h"

GameEntity *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800A3FB8(GameEntity *, s32);

void fn_80093D44(GameEntity *e) {
    GameVec3 v;
    GameEntity *object;
    if (e->state91 != 0) {
        return;
    }
    v = e->vector19C;
    v.x += 0.0f;
    v.y += 0.0f;
    v.z += 0.0f;
    object = fn_800C513C(0x126, 0, &v);
    if (object != 0) {
        fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
    }
    fn_80129E1C(e, 2, 0);
    fn_800A3FB8(e, 2);
    e->valueA4 = 0.0f;
    e->state91++;
}
