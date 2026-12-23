#include "game.h"
#include "game_entity.h"

typedef struct { u8 pad[0xE0]; u8 sub[0x1C]; f32 scale; } Table6764;
extern Table6764 lbl_8021DB80;
void fn_800DD9A0(GameEntity *e, void *a);
void fn_8003B5FC(GameVec3 *, s32, s32, s32, s32, s32);

void fn_800A6764(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameVec3 v;
    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        *(f32 *)((u8 *)e + 0xB0) += dt;
        if (*(f32 *)((u8 *)e + 0xB0) > 4.0f) {
            *(f32 *)((u8 *)e + 0xB0) = 4.0f;
        }
        lbl_8021DB80.scale = *(f32 *)((u8 *)e + 0xB0) * 0.7f * 40.0f;
        fn_800DD9A0(e, lbl_8021DB80.sub);
    } else {
        *(f32 *)((u8 *)e + 0xB0) = 1.0f;
    }
    v = e->vector19C;
    v.y += 40.0f;
    fn_8003B5FC(&v, *(f32 *)((u8 *)e + 0xB0) + 2.0f, 0x28, 0x3C, 0x28, 0x34D);
}
