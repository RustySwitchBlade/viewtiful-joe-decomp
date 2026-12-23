#include "game.h"
#include "game_entity.h"
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
GameEntity *fn_800C503C(int, int, int, int);
void fn_80129E1C(GameEntity *, int, int);
void fn_800FE8C0(GameEntity *, int, int);

void fn_80047D3C(GameEntity *e) {
    u8 state;
    u32 sub;
    f32 dt;
    u8 next;
    dt = *(f32 *)((u8 *)lbl_803381B0 + 0x52484);
    sub = (*(u16 *)((u8 *)e + 0x98)) & 3;
    state = e->state92;
    next = sub + 2;
    switch (state) {
    case 0:
        *(f32 *)((u8 *)e + 0xA4) = 130.0f;
        *(u8 *)((u8 *)e + 0x93) = next;
        *(f32 *)((u8 *)e + 0x7EC) = 3.2f;
    case 1:
        fn_800E348C(e, 37, sub, 0, *(u8 *)((u8 *)e + 0x93));
        *(u8 *)((u8 *)e + 0x7E7) = 1;
        *(u32 *)((u8 *)e + 0x7E8) = 0x80000000;
        *(f32 *)((u8 *)e + 0x64) -= 25.0f;
        e->state92 = 2;
    case 2:
        fn_800E36CC(e);
        if (*(f32 *)((u8 *)e + 0x64) <= *(f32 *)((u8 *)e + 0x2D4) &&
            *(u8 *)((u8 *)e + 0x7E7) == 0 &&
            *(f32 *)((u8 *)e + 0x7EC) <= 0.0f) {
            e->state92 = 3;
            return;
        }
        *(f32 *)((u8 *)e + 0x7EC) += dt * 0.7f;
        return;
    case 3:
        fn_800E348C(e, 5, 0, 0, 4);
        {
            GameEntity *obj = fn_800C503C(0x128, 1, *(u32 *)((u8 *)e + 0x84), 13);
            if (obj != 0) {
                *(u32 *)((u8 *)obj + 0x10C) = 0x1040100;
                *(f32 *)((u8 *)obj + 0x98) = 1.5f;
                *(f32 *)((u8 *)obj + 0x5C) = 0.5f;
                *(f32 *)((u8 *)obj + 0x9C) = 0.02f;
                *(s16 *)((u8 *)obj + 0xD4) = 50;
            }
        }
        {
            GameEntity *obj = fn_800C503C(0x128, 1, *(u32 *)((u8 *)e + 0x84), 16);
            if (obj != 0) {
                *(u32 *)((u8 *)obj + 0x10C) = 0x1040100;
                *(f32 *)((u8 *)obj + 0x98) = 1.5f;
                *(f32 *)((u8 *)obj + 0x5C) = 0.5f;
                *(f32 *)((u8 *)obj + 0x9C) = 0.02f;
                *(s16 *)((u8 *)obj + 0xD4) = 50;
            }
        }
        fn_80129E1C(e, 28, 0);
        e->state92++;
    case 4:
        if (fn_800E36CC(e) != 0)
            fn_800FE8C0(e, 1, 1);
        return;
    default:
        return;
    }
}
