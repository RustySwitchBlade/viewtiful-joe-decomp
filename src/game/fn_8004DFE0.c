#include "game.h"
extern const f32 lbl_801FA2B0[];
extern const f32 lbl_801FA2B4[];
extern const f32 lbl_801FA2B8[];
extern const f32 lbl_801FA2BC[];
void *memset();
u8 *fn_800C513C(int a, int b, GameVec3 *v);
void fn_800EA618(void *a, void *b, int c);
void fn_8004DFE0(GameEntity *e, int mode) {
    u8 *o;
    switch (mode) {
    case 0: {
        GameVec3 v;
        e->index9C4 = 0;
        e->flags9B6 |= 0x40;
        memset(&v, 0, 0xC);
        if (e->state94 == 0xD) {
            o = fn_800C513C(0x397, 0x15, &v);
        } else {
            o = fn_800C513C(0x123, 0x15, &v);
        }
        if (o != 0) {
            u8 *p = o + 0x114;
            *(f32 *)(o + 0x238) = lbl_801FA2B0[0];
            *(f32 *)(o + 0x98) = lbl_801FA2B4[0];
            *(u32 *)(o + 0x10C) = 0x01040100;
            fn_800EA618(o + 0x258, e, 0);
            *(f32 *)p = v.x;
            *(f32 *)(p + 4) = v.y;
            *(f32 *)(p + 8) = v.z;
            *(s32 *)(p + 0xC) = 0;
            p[0x10] = e->kind90;
            p[0x11] = e->state91;
            p[0x12] = e->state92;
            p[0x13] = e->state93;
            *(f32 *)(p + 0x14) = *(f32 *)(o + 0x98);
        }
        *(u8 **)((u8 *)e + 0xFEC) = o;
        break;
    }
    case 1:
        o = *(u8 **)((u8 *)e + 0xFEC);
        e->flags9B6 &= ~0x40;
        if (o != 0) {
            *(f32 *)(o + 0xC4) = lbl_801FA2B8[0];
            *(u32 *)(o + 0x10C) = 0x01040100;
            *(s16 *)(o + 0xD4) = 0;
            *(u32 *)(o + 0xD0) &= ~0x3000;
            fn_800EA618(o + 0x258, 0, 0);
            o[0xA4] = 3;
            *(f32 *)(o + 0xA0) = lbl_801FA2BC[0];
        }
        *(u8 **)((u8 *)e + 0xFEC) = 0;
        break;
    }
}
