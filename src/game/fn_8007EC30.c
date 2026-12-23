#include "game.h"

typedef f32 Mtx34[3][4];

int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_80018CF0(GameEntity *entity, int modeA, int modeB);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void fn_80080BF4(GameEntity *entity, Mtx34 m, GameVec3 *a, GameVec3 *b);
void fn_80080DB4(GameEntity *entity, int id, GameVec3 *v);
void fn_800A26D0(GameEntity *entity);
void fn_8007CA90(void *entity);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* Step 7 of the action run by fn_8007EFF8; state93 is the current part of it. */
void fn_8007EC30(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    Mtx34 m;
    GameVec3 a;
    GameVec3 b;

    switch (e->state93) {
    case 0:
        fn_800E348C(e, 0x71, 0, 0, 4);
        fn_80018CF0(e, 2, 2);
        e->flags17C |= 0xC000;
        e->state93++;
    case 1:
        if (fn_800E36CC(e)) {
            e->state93++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x72, 0, 0, 1);
        e->state93++;
    case 3:
        if (fn_800E36CC(e)) {
            e->state93 = 4;
        }
        if (e->valueF4 >= 4.0f) {
            fn_80129E1C(e, 0x2D, 0);
            e->valueA4 = 0.0f;
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                e->state93 = 5;
            } else {
                e->state93 = 4;
            }
        }
        break;
    case 4:
        e->valueA4 += dt;
        if (e->valueA4 >= 10.0f) {
            e->state93++;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->state93 = 5;
        }
        break;
    case 5:
        fn_800F89C4(m, e->transform.rotation);
        a.x = 3.0f;
        a.y = -5.0f;
        a.z = 0.0f;
        b.x = a.x;
        b.y = a.y - 100.0f;
        b.z = a.z;
        fn_80080BF4(e, m, &a, &b);
        a.x = 40.0f;
        a.y = 0.0f;
        a.z = 0.0f;
        fn_80080DB4(e, 12, &a);
        a.x = -3.0f;
        a.y = 165.0f;
        a.z = -23.0f;
        b.x = a.x;
        b.y = a.y + 100.0f;
        b.z = a.z;
        fn_80080BF4(e, m, &a, &b);
        a.x = -45.0f;
        a.y = 0.0f;
        a.z = 40.0f;
        fn_80080DB4(e, 8, &a);
        fn_80129E1C(e, 0x18, 0);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        e->flags7A8 &= ~0x100;
        e->flags7A8 &= ~0x1000;
        e->state93++;
    case 6:
        if (fn_800E36CC(e)) {
            e->state93++;
        }
        break;
    case 7:
        fn_800E348C(e, 0x73, 0, 0, 2);
        if (e->state94 == 0x14) {
            fn_8007CA90(e);
        }
        e->state93++;
    case 8:
        if (fn_800E36CC(e)) {
            if (e->state94 == 0x14) {
                fn_800FE8C0(e, 1, 1);
            } else if (e->flag7D0 > 5) {
                fn_800FE8C0(e, 1, 30);
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        }
        break;
    }
}
