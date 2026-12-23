#include "game.h"
#include "game_entity.h"
extern const f32 lbl_801F9C74[];
extern const f32 lbl_801F9C78[];
extern const f32 lbl_801F9C7C[];
extern const f32 lbl_801F9C80[];
extern const f32 lbl_801F9C84[];
extern const f32 lbl_801F9C88[];
extern const f32 lbl_801F9C8C[];
void fn_800E348C(GameEntity *e, int a, int b, int c, int d);
void fn_80129E1C(GameEntity *e, int a, int b);
void fn_800A1924(GameEntity *e, void *a, void *b, int c, int d);
void fn_800A0C40(GameEntity *e, void *a, int b, f32 c);
void fn_800E36CC(GameEntity *e);
void fn_800A26D0(GameEntity *e);
void fn_800A1B68(GameEntity *e);
void fn_800FE8C0(GameEntity *e, int a, int b);

void fn_80047B94(GameEntity *e) {
    u32 state = (*(u16 *)((u8 *)e + 0x98)) & 3;
    u32 next = state + 4;
    u32 index = state * 15;
    u8 old = *(u8 *)((u8 *)e + 0x92);
    f32 dt = *(f32 *)((u8 *)lbl_803381B0 + 0x52484);
    f32 a[4];
    f32 b[3];
    switch (old) {
    case 0: {
        int type = 15;
        int mode = 1;
        register GameEntity *arg __asm__("r3");
        __asm__ volatile("" ::: "r3");
        arg = e;
        __asm__ volatile("");
        __asm__ volatile("" : "+r"(type), "+r"(mode));
        fn_800E348C(arg, type, index, mode, next);
        fn_80129E1C(e, 7, 0);
        if (*(f32 *)((u8 *)e + 0x7DC) <= lbl_801F9C74[0])
            *(f32 *)((u8 *)e + 0x7DC) = lbl_801F9C78[0];
        *(u32 *)((u8 *)e + 0x7A8) |= 0x100;
        *(u32 *)((u8 *)e + 0x8C) |= 0x8000;
        *(f32 *)((u8 *)e + 0x7C4) = lbl_801F9C74[0];
        a[1] = lbl_801F9C7C[0];
        b[0] = lbl_801F9C80[0];
        b[2] = lbl_801F9C84[0];
        a[0] = lbl_801F9C74[0];
        a[2] = lbl_801F9C74[0];
        b[1] = lbl_801F9C74[0];
        fn_800A1924(e, a, b, 3, 1);
        a[1] = lbl_801F9C88[0];
        a[0] = lbl_801F9C74[0];
        a[2] = lbl_801F9C74[0];
        fn_800A0C40(e, a, 1, lbl_801F9C8C[0]);
        *(u8 *)((u8 *)e + 0x830) = old;
        *(u8 *)((u8 *)e + 0x92) += 1;
    }
    case 1:
        fn_800E36CC(e);
        *(f32 *)((u8 *)e + 0x7DC) -= dt;
        if (!(*(f32 *)((u8 *)e + 0x7DC) <= lbl_801F9C74[0])) {
        } else {
            fn_800A26D0(e);
            fn_800A1B68(e);
            *(u32 *)((u8 *)e + 0x7A8) &= ~0x100;
            fn_800FE8C0(e, 1, 1);
        }
        break;
    default:
        break;
    }
}
