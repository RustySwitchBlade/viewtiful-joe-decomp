#include "game.h"
#include "game_entity.h"

void PSMTXMultVec(void *m, GameVec3 *in, GameVec3 *out);
GameEntity *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);

void fn_80094978(GameEntity *e, s32 size) {
    GameVec3 v;
    f32 scales[4] = {0.2f, 0.4f, 1.0f, 2.0f};
    GameEntity *object;
    v.x = 0.0f;
    v.y = 90.0f;
    v.z = 0.0f;
    PSMTXMultVec(*(void **)((u8 *)e + 0x84), &v, &v);
    object = fn_800C513C(0x126, 0, &v);
    if (object != 0) {
        fn_800C52FC(object, 0x8000, 0x80, 0x10, 0, 1.0f, scales[size], 0.06f, 0.0f);
    }
}
