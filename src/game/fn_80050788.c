#include "game.h"
extern const f32 lbl_801FA498[];
extern const f32 lbl_801FA49C[];
extern const f32 lbl_801FA4A0[];
extern const f32 lbl_801FA4A4[];
extern const f32 lbl_801FA4A8[];
extern const f32 lbl_801FA4AC[];
extern const f32 lbl_801FA4B0[];
void fn_8004E58C(GameEntity *e);
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
void fn_80129E1C(GameEntity *e, int a, int b);
void fn_800A1924(GameEntity *e, GameVec3 *a, GameVec3 *b, int c, int d);
int fn_800E36CC(GameEntity *e);
void fn_800A1B68(GameEntity *e);
int fn_8004D6F4(GameEntity *e, int a, int b);
void fn_80050788(GameEntity *e) {
    GameVec3 a;
    GameVec3 b;
    switch (e->state92) {
    case 0:
        fn_8004E58C(e);
        *(f32 *)((u8 *)e + 0x9E0) = lbl_801FA498[0];
        fn_800E348C(e, 0xD, 0, 1, 4);
        fn_80129E1C(e, 9, 0);
        a.x = lbl_801FA49C[0];
        a.y = lbl_801FA4A0[0];
        a.z = lbl_801FA49C[0];
        b.x = lbl_801FA4A4[0];
        b.y = lbl_801FA49C[0];
        b.z = lbl_801FA4A8[0];
        if (!(e->flags7A8 & 0x100)) {
            *(s16 *)((u8 *)e + 0x1050) = 0;
            *(f32 *)((u8 *)e + 0x7DC) = lbl_801FA4AC[0];
            e->state1041 = 0;
        }
        fn_800A1924(e, &a, &b, 3, 1);
        e->state92 = 1;
        e->flags7A8 |= 0x100;
    case 1:
        fn_800E36CC(e);
        if (*(u32 *)((u8 *)e + 0x174) & 0x10000) {
            *(f32 *)((u8 *)e + 0x7DC) -= lbl_801FA4B0[0];
            if (*(f32 *)((u8 *)e + 0x7DC) < lbl_801FA49C[0]) {
                fn_800A1B68(e);
                e->flags7A8 &= ~0x100;
                *(f32 *)((u8 *)e + 0x9E0) = lbl_801FA4AC[0];
                fn_8004D6F4(e, 1, 0);
            }
        }
        break;
    }
}
