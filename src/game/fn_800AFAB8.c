#include "game.h"

typedef struct HitTable {
    u8 pad0[0x1C];
    f32 scaleX, scaleY, scaleZ;
} HitTable;

void fn_8003B2D8(void *, s32);
void fn_800B32FC(void *thing, void (*callback)(void *, s32), u16 duration, u32 limit);
f32 fn_80032E28(GameEntity *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800A42C4(GameEntity *, int, int, u32, int);
int fn_80129E1C(GameEntity *, int, int);
int fn_800E36CC(GameEntity *);
GameEntity *fn_800B5A04(GameEntity *entity, s32 kind);
void fn_800FE808(GameEntity *, f32 speed, f32 angle);
void fn_800B33B8(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800DD9A0(GameEntity *, HitTable *);
void fn_8003B5FC(GameVec3 *, s32, s16, s16, s16, s32);
extern HitTable lbl_8021E644;

void fn_800AFAB8(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    e->valueA4 += step;
    switch (e->state92) {
    case 0:
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x30;
        e->state830 = 0xFF;
        fn_800B32FC(e, fn_8003B2D8, 1000, 0);
        e->angle2EC = fn_80032E28(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, 3.1415927f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        fn_800A42C4(e, 0x17, 0, 0, 3);
        fn_80129E1C(e, 0x24, 0);
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (e->valueF4 >= 17.0f) {
            e->mode9B4 |= 1;
            if (e->state91 == 2) {
                fn_800B5A04(e, 0);
            } else {
                fn_800B5A04(e, 1);
            }
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->state92++;
            fn_80129E1C(e, 0x37, 0);
        }
        break;
    case 3:
        fn_800FE808(e, step * 45.0f, e->transform.rotation.y);
        if (e->valueA4 > 100.0f) {
            e->mode9B4 &= ~1;
            fn_800A42C4(e, 0xF, 0x11, 0, 1);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 4:
        fn_800E36CC(e);
        if (e->valueA4 > 20.0f) {
            fn_80129E1C(e, 0x38, 0);
            fn_800B33B8(e);
            e->state92++;
        }
        break;
    case 5:
        fn_800E36CC(e);
        if (e->flags174 & 0x10000) {
            e->state830 = 0xFF;
            e->flags7A8 |= 0x30;
            fn_800FE8C0(e, 1, 12);
        }
        break;
    }
    if (e->state92 >= 1 && e->state92 <= 5) {
        HitTable *table = &lbl_8021E644;
        GameVec3 pos;

        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->timerB0 += step * 0.008333334f;
            if (e->timerB0 > 2.0f) {
                e->timerB0 = 2.0f;
            }
        }
        pos = e->position184;
        fn_800067D0(e->group794, e->flags8C & 0x80000, &pos, &e->transform.rotation, 0, &pos, 0, 0);
        table->scaleX = table->scaleY = table->scaleZ = e->timerB0 * 45.0f;
        fn_800DD9A0(e, table);
        fn_8003B5FC(&pos, e->timerB0 + 3.0f, e->timerB0 * 30.0f, e->timerB0 * 20.0f, e->timerB0 * 30.0f, 0x34D);
    }
}
