#include "game.h"
#include "game_entity.h"

f32 fn_80032EF8(f32 a);
void PSVECSubtract(const GameVec3* a, const GameVec3* b, GameVec3* ab);
f32 PSVECMag(const GameVec3* v);

/* Distance from position to lbl_802C6280, with z wrapped */
f32 fn_80032D24(GameVec3 position) {
    GameEntity* other = &lbl_802C6280;
    GameVec3 delta;

    PSVECSubtract(&other->transform.position, &position, &delta);
    delta.z = (f32)((s32)(other->transform.position.z - position.z) % (s32)lbl_803381B0->period);
    delta.z = fn_80032EF8(delta.z);
    return PSVECMag(&delta);
}
