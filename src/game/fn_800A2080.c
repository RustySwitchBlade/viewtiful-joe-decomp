#include "game.h"

void fn_800067D0(s32, s32, void *, void *, GameVec3 *, GameVec3 *, s32, s32);
void *fn_800C513C(s32, s32, GameVec3 *);
extern f32 lbl_801FECDC[];
extern f32 lbl_801FECE0[];
extern f32 lbl_801FECE4[];

void *fn_800A2080(void *arg, GameVec3 *position) {
    u8 *e = (u8 *)arg;
    GameVec3 local;
    u8 *object;
    register u32 object_flags asm("r0");
    register f32 scale asm("fr0");
    register f32 offset asm("fr13");
    u8 *ret;

    if (position == 0) {
        local.x = lbl_801FECDC[0];
        local.y = lbl_801FECDC[0];
        local.z = lbl_801FECDC[0];
    } else {
        local.x = position->x;
        local.y = position->y;
        local.z = position->z;
    }
    fn_800067D0((s8)e[0x794], *(u32 *)(e + 0x8c) & 0x00080000,
                e + 0x60, e + 0x6c, &local, &local, 0, 0);
    object = (u8 *)fn_800C513C(0x126, 1, &local);
    if (object != 0) {
        object_flags = *(u32 *)(object + 0xd0);
        scale = lbl_801FECE0[0];
        offset = lbl_801FECE4[0];
        *(u32 *)(object + 0xd0) = object_flags | 0x2000;
        *(f32 *)(object + 0x98) = scale;
        ret = object;
        *(f32 *)(object + 0x9c) = offset;
        return ret;
    }
    return 0;
}
