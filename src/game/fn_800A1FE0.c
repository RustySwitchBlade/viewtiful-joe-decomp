#include "game.h"

void fn_800067D0(s32, s32, void *, void *, GameVec3 *, GameVec3 *, s32, s32);
void *fn_800C513C(s32, s32, GameVec3 *);
extern f32 lbl_801FECD8[];

void *fn_800A1FE0(void *arg, GameVec3 *position) {
    u8 *e = (u8 *)arg;
    GameVec3 local;
    void *result;
    if (position == 0) {
        local.x = lbl_801FECD8[0];
        local.y = lbl_801FECD8[0];
        local.z = lbl_801FECD8[0];
    } else {
        local.x = position->x;
        local.y = position->y;
        local.z = position->z;
    }
    fn_800067D0((s8)e[0x794], *(u32 *)(e + 0x8c) & 0x00080000,
                e + 0x60, e + 0x6c, &local, &local, 0, 0);
    result = fn_800C513C(0x141, 5, &local);
    if (result != 0) {
        return result;
    }
    return 0;
}
