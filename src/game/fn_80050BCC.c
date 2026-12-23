#include "game.h"
extern const f32 lbl_801FA4DC[];
extern const f32 lbl_801FA4E0[];
extern const f32 lbl_801FA4E4[];
extern const f32 lbl_801FA4E8[];
extern u8 lbl_80217384[];
void fn_800DD9A0(GameEntity *e, void *a);
int fn_8019D630(void);
void fn_80129E1C(GameEntity *e, int a, int b);
int fn_800FE8C0(GameEntity *e, int a, int b);
int fn_800E36CC(GameEntity *e);
void fn_800A1B68(GameEntity *e);
int fn_8004D6F4(GameEntity *e, int a, int b);
void fn_80050BCC(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        fn_800DD9A0(e, lbl_80217384);
        if (fn_8019D630() & 1) {
            fn_80129E1C(e, 3, 0);
        } else {
            fn_80129E1C(e, 5, 0);
        }
        if (!(e->flags7A8 & 0x100)) {
            (*(s16 *)((u8 *)e + 0xFB4))++;
            if (*(s16 *)((u8 *)e + 0xFB4) > 2) {
                *(s16 *)((u8 *)e + 0xFB4) = 0;
                e->state830 = 0;
                e->flags7A8 |= 0x10;
                fn_800FE8C0(e, 1, 4);
                break;
            }
        }
        if (e->transform.position.z < lbl_802C6280.transform.position.z) {
            e->transform.rotation.y = lbl_801FA4DC[0];
            e->transform.position.z = e->transform.position.z - lbl_801FA4E0[0];
        } else {
            e->transform.rotation.y = lbl_801FA4E4[0];
            e->transform.position.z = e->transform.position.z + lbl_801FA4E0[0];
        }
        if (*(f32 *)((u8 *)e + 0x9E0) <= lbl_801FA4DC[0]) {
            *(f32 *)((u8 *)e + 0x9E0) = lbl_801FA4E8[0];
        }
        e->state92++;
    case 1:
        *(f32 *)((u8 *)e + 0x9E0) -= dt;
        if (fn_800E36CC(e) != 0) {
            *(f32 *)((u8 *)e + 0x7DC) = lbl_801FA4DC[0];
            fn_800A1B68(e);
            e->state830 = 0;
            e->flags7A8 &= ~0x100;
            fn_8004D6F4(e, 1, 0);
        }
        break;
    }
}
