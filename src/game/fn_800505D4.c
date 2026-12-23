#include "game.h"
extern const f32 lbl_801FA480[];
extern const f32 lbl_801FA484[];
extern const f32 lbl_801FA488[];
extern const f32 lbl_801FA48C[];
extern const f32 lbl_801FA490[];
extern const f32 lbl_801FA494[];
extern u8 lbl_802175B4[];
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *e);
void fn_80129E1C(GameEntity *e, int a, int b);
void fn_800DD9A0(GameEntity *e, void *a);
int fn_8004D6F4(GameEntity *e, int a, int b);
void fn_800505D4(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    u8 s = e->state92;
    switch (s) {
    case 0:
        fn_800E348C(e, 7, 0, 0, 4);
        fn_80129E1C(e, 0xE, 0);
        *((u8 *)e + 0x796) = s;
        *(f32 *)((u8 *)e + 0xA4) = lbl_801FA480[0];
        e->state92 = 1;
    case 1:
        fn_800E36CC(e);
        *(f32 *)((u8 *)e + 0xA4) += dt;
        if (*(f32 *)((u8 *)e + 0xA4) >= lbl_801FA484[0] && *(f32 *)((u8 *)e + 0xA4) <= lbl_801FA488[0] && *((u8 *)e + 0x796) == 0) {
            fn_800DD9A0(e, lbl_802175B4);
        }
        if (*(u32 *)((u8 *)e + 0x174) & 0x10000) {
            *(f32 *)((u8 *)e + 0x9E0) = lbl_801FA480[0];
            e->transform.rotation.y += lbl_801FA48C[0];
            while (e->transform.rotation.y >= lbl_801FA48C[0]) {
                e->transform.rotation.y -= lbl_801FA490[0];
            }
            while (e->transform.rotation.y <= lbl_801FA494[0]) {
                e->transform.rotation.y += lbl_801FA490[0];
            }
            e->flags8C |= 0x00800000;
            fn_800E348C(e, 0, 0, 0x80000001, 0);
            fn_8004D6F4(e, 1, 0);
        }
        break;
    }
}
