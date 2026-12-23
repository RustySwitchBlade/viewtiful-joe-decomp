#include "game.h"
#include "game_entity.h"

GameEntity *fn_8019D610(u32 a, int b);
void PSMTXMultVec(void *m, GameVec3 *in, GameVec3 *out);
GameEntity *fn_800C513C(s32, s32, GameVec3 *);

void fn_80090000(GameEntity *e, int b) {
    GameEntity *owner = fn_8019D610(*(u32 *)((u8 *)e + 0x84), b);
    s8 offsets[18] = {10, -25, 36, -45, 18, -9, 10, -25, 36, -45, 18, -9, 10, -25, 36, -45, 18, -9};
    u32 flags = e->flags8C;
    e->flags8C = flags & ~0x8000;
    if (!(flags & 0x00400000)) {
        owner->transform.position.z += offsets[lbl_803381B0->value52430];
    }
    if (lbl_803381B0->value52430 == 1) {
        e->flags8C |= 0x8000;
        owner->transform.position.z = 0.0f;
    }
}

void fn_800900E8(GameEntity *e) {
    GameEntity *owner;
    GameEntity *object;
    GameVec3 v;
    owner = fn_8019D610(*(u32 *)((u8 *)e + 0x84), 0);
    v.x = owner->transform.position.x - 80.0f;
    v.y = owner->transform.position.y + 200.0f;
    v.z = owner->transform.position.z;
    PSMTXMultVec(owner, &v, &v);
    object = fn_800C513C(0x12A, 1, &v);
    if (object != 0) {
        *(u32 *)((u8 *)object + 0xD0) |= 0x2000;
        *(f32 *)((u8 *)object + 0x9C) = 0.1f;
    }
}
