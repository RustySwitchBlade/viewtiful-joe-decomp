#include "game.h"
#include "game_entity.h"

extern u8 lbl_8021DBB8[];
extern u8 lbl_8021DC28[];
extern GameVec3 lbl_8021DB0C[];
void fn_800DD9A0(GameEntity *e, void *a);
s32 fn_800A0740(GameEntity *, s32);
void fn_801A8D30(GameEntity *entity, f32 value);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800A62D8(GameEntity *e) {
    e->flags8C = (e->flags8C & ~0x9700) | 0x110010;
    e->alpha277 = 0;
    e->value2E8 = 10000.0f;
    fn_800DD9A0(e, lbl_8021DBB8);
    fn_800DD9A0(e, lbl_8021DC28);
    fn_800A0740(e, 4000);
    e->transform.rotation.y = 0.0f;
    fn_801A8D30(e, 1.4f);
    *(s16 *)((u8 *)e + 0x7F4) = 0;
    e->flags7A8 |= 0x30;
    *(s16 *)((u8 *)e + 0x7F6) = 0;
    e->transform.position = lbl_8021DB0C[e->state95 & 7];
    *(void **)((u8 *)e + 0xFE0) = 0;
    e->state95 = (e->state95 >> 3) & 1;
    fn_800FE8C0(e, 1, 1);
}
