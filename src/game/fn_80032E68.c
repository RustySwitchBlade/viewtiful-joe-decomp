#include "game_entity.h"

f32 fn_80032EF8(f32 a);

/* Angle from entity to lbl_802C6280 in the plane, with both z values wrapped */
f32 fn_80032E68(GameEntity* entity) {
    GameVec3 a = entity->transform.position;
    GameVec3 b = lbl_802C6280.transform.position;

    a.z = fn_80032EF8(a.z);
    b.z = fn_80032EF8(b.z);
    return fn_800E91BC(&a, &b);
}
