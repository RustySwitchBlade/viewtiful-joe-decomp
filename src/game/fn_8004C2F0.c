#include "game.h"
extern const f32 lbl_801FA0C0[];
extern const f32 lbl_801FA0C4[];
extern const f32 lbl_801FA0C8[];
extern const f32 lbl_801FA0CC[];
extern const f32 lbl_801FA0D0[];
extern const f32 lbl_801FA0D4[];
extern const f32 lbl_801FA0D8[];
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *e);
void fn_800FE808(GameEntity *e, f32 a, f32 b);
void fn_800FE8D8(GameEntity *e, int a, int b, int c, int d);
void fn_8004C2F0(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 3, 0, 0x14, 4);
        e->state7E7 = 1;
        e->value7EC = lbl_801FA0C0[0];
        e->speed7F0 = lbl_801FA0C4[0];
        e->flags7E8 = 0x80000101;
        if (e->transform.rotation.y <= lbl_801FA0C8[0]) {
            e->flags7E8 = 0x82000101;
        } else {
            e->flags7E8 = 0x81000101;
        }
        if (e->transform.rotation.y < lbl_801FA0C8[0]) {
            e->transform.rotation.y = lbl_801FA0CC[0];
        } else {
            e->transform.rotation.y = lbl_801FA0D0[0];
        }
        e->state93++;
    case 1:
        fn_800E36CC(e);
        if (e->value7EC > lbl_801FA0CC[0]) {
            e->value7EC = dt * lbl_801FA0D4[0] + e->value7EC;
        } else {
            e->value7EC = dt * lbl_801FA0D8[0] + e->value7EC;
        }
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0) {
            fn_800FE8D8(e, 1, 1, 0, 0);
        }
        break;
    }
}
