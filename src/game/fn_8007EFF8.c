#include "game.h"

int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_80018CF0(GameEntity *entity, int modeA, int modeB);
void fn_80080E3C(GameEntity *entity);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_80129D10(int a, int b);
s32 fn_800C3358(void *object, s32 id);
void fn_8019CAC0(void *object);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_800A26D0(GameEntity *entity);
void fn_8007C9D8(GameEntity *entity);
void fn_8007E134(GameEntity *entity);
void fn_8007E588(GameEntity *entity);
void fn_8007E8DC(GameEntity *entity);
void fn_8007EC30(GameEntity *entity);

/* Runs an action of an entity; state92 is the current step. Steps 0-2 turn it toward the player and
 * then to one of two facings; step 3 picks one of the steps 4-7 from the angle to the player. */
void fn_8007EFF8(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    struct GameWorldObject *object;
    f32 angle;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x6B, 0, 0, 4);
        if (!(lbl_803381B0->flagsA70 & 0x08000000)
            && !(e->state1041 == 2 && (lbl_803381B0->flagsAA4 & 0x08000000))) {
            if (e->state1041 != 1) {
                fn_80129D10(0, 0x3F);
            }
            e->value1050 = 12000;
            e->value1054 = 0;
            e->state1041 = 1;
            e->state830 = 0xFF;
        }
        e->flags7A8 |= 0x1000;
        if (e->state94 == 0x14) {
            fn_8007C9D8(e);
        }
        e->state92++;
    case 1:
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                               e->transform.rotation.y, dt * 0.10471976f * 2.0f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (fn_800E36CC(e)) {
            e->state92++;
        }
        break;
    case 2:
        if (e->transform.rotation.y < 1.5707964f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        fn_800E348C(e, 0x6C, 0, 1, 4);
        fn_80018CF0(e, 1, 1);
        e->flags17C &= ~0xC000;
        fn_80080E3C(e);
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->index9C = 0;
        } else {
            e->index9C = 1;
        }
        e->value9E = 0;
        e->state92++;
    case 3:
        if (fn_800E36CC(e)) {
            e->value9E++;
            if (e->value9E <= 1) {
                fn_80129E1C(e, 0x27, 0);
                break;
            }
        } else if (!(lbl_803381B0->flagsAA4 & 0x40000000) || e->index9C == 0) {
            break;
        }
        object = e->objectFE8;
        if (object != NULL && fn_800C3358(object, 0x297)) {
            fn_8019CAC0(object);
        }
        e->objectFE8 = NULL;
        object = e->objectFE4;
        if (object != NULL && fn_800C3358(object, 0x297)) {
            fn_8019CAC0(object);
        }
        e->objectFE4 = NULL;
        angle = fn_800E9124(&e->transform.position, &player->transform.position);
        if (e->transform.rotation.y > 1.5707964f) {
            angle = 3.1415927f - angle;
        }
        while (angle >= 3.1415927f) {
            angle -= 6.2831855f;
        }
        while (angle <= -3.1415927f) {
            angle += 6.2831855f;
        }
        if (angle > 0.95993108f || angle < -0.95993108f) {
            e->state92 = 7;
        } else if (angle > 0.22689281f && angle < 1.2217306f) {
            e->state92 = 5;
        } else if (angle < -0.22689281f && angle > -1.2217306f) {
            e->state92 = 6;
        } else {
            e->state92 = 4;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_80018CF0(e, 2, 2);
            e->flags17C |= 0xC000;
            e->state93 = 2;
        } else {
            e->state93 = 0;
        }
        e->flag7D0++;
        e->countFB4 = 0;
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        break;
    case 4:
        fn_8007E134(e);
        break;
    case 5:
        fn_8007E588(e);
        break;
    case 6:
        fn_8007E8DC(e);
        break;
    case 7:
        fn_8007EC30(e);
        break;
    }
}
